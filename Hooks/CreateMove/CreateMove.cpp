#include "CreateMove.h"
#include "../../SE/SE.h"
#include "../../Lua/Lua/CallbackSystem.h"

typedef bool (*fnCreateMove)(ClientModeShared* pThis, float flInputSampleTime, CUserCmd* cmd);
fnCreateMove oCreateMove;

// Byte 0 of the 6-byte near branch in CL_Move (0f 84/85 disp32) that skips
// CL_SendMove when the engine's own "send packet" flag is false.
static constexpr uint8_t jzOpcode = 0x84;   // je  -> normal behaviour
static constexpr uint8_t jnzOpcode = 0x85;  // jne -> inverted (force no send)

static uint8_t* jePtr = nullptr;

static bool __fastcall hkCreateMove(ClientModeShared* pThis, float flInputSampleTime, CUserCmd* cmd) {
    if (g_rClient) {
        Callbacks.Call("PreCreateMove", [cmd](CLuaInterface* L) {
            L->PushUserType(cmd, LUATYPE_UserCmd);
            return 1;
        });
    }

    bool bRet = oCreateMove(pThis, flInputSampleTime, cmd);

    if (g_rClient) {
        Callbacks.Call("CreateMove", [cmd](CLuaInterface* L) {
            L->PushUserType(cmd, LUATYPE_UserCmd);
            return 1;
        }, [&bRet](CLuaInterface* L) {
             if (L->IsType(-1, LUATYPE_Bool)) 
                 bRet = L->GetBool(-1);
        });
    }

    return bRet; 
}

using fnCCreateMove = void(__fastcall*)(CHLClient* self, int sequence_number, float input_sample_frametime, bool active);
fnCCreateMove oCCreateMove = nullptr;

void __fastcall hkCCreateMove(CHLClient* self, int sequence_number, float input_sample_frametime, bool active) {

    oCCreateMove(self, sequence_number, input_sample_frametime, active);
    if (jePtr) {
        // Only the condition opcode byte is swapped; the branch displacement is left untouched.
        jePtr[1] = g_bSendPacket ? jzOpcode : jnzOpcode;
    }
}

// NOTE: CInput::GetUserCmd (vtable slot 8, client.dll 12/12/2026 @0x2770A0) is NOT hooked.
// The engine implementation is:
//   idx = seq % 90; cmd = m_pCommands[idx] (+0xD0, stride 0x13C);
//   if (cmd->m_iCommandNumber != seq) return nullptr; return cmd;
// Hooking it with a m_pVerifiedCommands-based lookup made WriteUsercmdDeltaToBuffer /
// CL_Move pull wrong commands into the network buffer (malformed UserCmds, tickbase desync).

void CreateMove::Create() {
    // engine.dll 12/12/2026: CL_Move+0x170 = "40 84 ff | 0f 84 fa 00 00 00" (testb %dil,%dil ; je 0x1800971a3)
    // jePtr points at the 0f 84 instruction; jePtr[1] is the 0x84/0x85 opcode byte.
    std::uintptr_t jeInstr = Memory::FindSignature("engine.dll", "40 84 FF 0F 84 ?? ?? ?? ?? 8B 05");
    jePtr = reinterpret_cast<uint8_t*>(jeInstr) + 3;
    DWORD dummy;
    VirtualProtect(jePtr, 8, PAGE_EXECUTE_READWRITE, &dummy);
    MH_CreateHook(VMT::GetVTable(g_pClient)[21], &hkCCreateMove, reinterpret_cast<void**>(&oCCreateMove));
    MH_CreateHook(VMT::GetVTable(g_pClientMode)[21], &hkCreateMove, reinterpret_cast<void**>(&oCreateMove));
    Log(LT_SCS, "Hooked ClientModeShared::CreateMove");
}

void CreateMove::Destroy() {}