#pragma once
#include <Windows.h>

#include "Classes/CUserCmd.h"
#include "Interfaces/CHLClient.h"
#include "Interfaces/ClientModeShared.h"
#include "Interfaces/IVEngineClient.h"
#include "Interfaces/IClientEntityList.h"

#include "Interfaces/IMoveHelper.h"
#include "../Lua/Lua.h"
#include "../Util/Util.h"
#include "Classes/CGlobalVars.h"
#include "Interfaces/ISurface.h"
#include "Interfaces/CPrediction.h"
#include "Classes/CClientState.h"
#include "../Lua/Lua/LuaShared.h"

#include "Interfaces/ConVar.h"
#include "Simulation.h"
#include "Interfaces/CInput.h"
#include "Interfaces/IMemAlloc.h"
#include "Classes/UtlVector.h"

inline INetChannel* chan;


class LuaLibraryFunc {
public:
    const char* m_pszName;
    char m_pad[4];
    CFunction m_pfnHandler;
};

class LuaLibrary {
public:
    virtual ~LuaLibrary() = default;
    virtual bool _UnkBool() = 0;
    virtual void _UnkVoid() = 0;

    bool m_bUnkBool;
    const char* m_pszTable;
    CUtlVector<LuaLibraryFunc*> m_vecLibFuncs;
};

struct LuaLibraryHolder_t {
    LuaLibraryHolder_t* m_pNext;
    size_t m_nSize;
    LuaLibrary* m_pLibrary;
};

class LuaClass {
public:
    virtual void SetMetaMethods() = 0;
    const char* m_pszName;
    const char* m_pszBaseClass;
    char m_pad[4];
    CUtlVector<LuaLibraryFunc*>* m_pvecLibFuncs;
    char m_pad2[28];
};

struct LuaClassHolder_t {
    CUtlVector<LuaClass*> m_vecClasses;
};


inline LuaLibraryHolder_t* g_pLuaLibraries;
inline LuaClassHolder_t* g_pLuaClasses;

// Interfaces

inline bool bProblem = false;

typedef void* (*CreateInterface_fn)(const char* szName, int* iReturnCode);
template<typename T> T GetInterface(const char* szModule, const char* szName) {
    HMODULE Handle = GetModuleHandle(szModule);

    if (!Handle)
        return nullptr;

    static CreateInterface_fn CreateInterface = (CreateInterface_fn)GetProcAddress(Handle, "CreateInterface");

    if (!CreateInterface)
        return nullptr;

    auto a = (T)CreateInterface(szName, 0);
    if (!(uintptr_t)a) {
        Log(LT_ERR, "failed to grab interface %s retard", szName);
        bProblem = true; 
    }

    return a;
}

inline CHLClient* g_pClient;
inline ClientModeShared* g_pClientMode;
inline IVEngineClient* g_pEngine;
inline IClientEntityList* g_pEntityList;
inline IMoveHelper* g_pMoveHelper;
inline CGlobalVars* g_pGlobalVars;
inline CClientState* g_pClientState;
inline ISurface* g_pSurface;
inline CPrediction* g_pPrediction;
inline IGameMovement* g_pMovement;
inline ILuaShared* g_pLuaShared;
inline ILuaInterface* g_pMenu;
inline CLuaInterface* g_rClient;
inline ILuaInterface* g_pServer;
inline CCVar* g_pCVars; 
inline CInput* g_pInput; 
// g_pMemAlloc is declared inline in Classes/UtlVector.h
inline void* g_pLuaGameCallback; 

inline bool g_bVerbosing = false;
inline const char* g_strVerboseSrc = "@lua/asdasd.lua"; 

inline void g_fnGrabAllInterfaces() {
    g_pClient = GetInterface<CHLClient*>("client.dll", "VClient017");
    g_pEntityList = GetInterface<IClientEntityList*>("client.dll", "VClientEntityList003");
    g_pEngine = GetInterface<IVEngineClient*>("engine.dll", "VEngineClient015");
    g_pClientMode = *reinterpret_cast<ClientModeShared**>(Memory::GetAbsAddress(VMT::GetVTable<std::uintptr_t>(g_pClient, 10)));
    // The pattern ends with the opcode bytes `48 8B 0D` of `mov rcx, [rip+disp32]` (at pattern+18);
    // GetAbsAddress expects the instruction start, so +18 (not +21, which is the disp32 itself).
    // 12/12/2026 client.dll: instruction @ 0x2520FF -> 0xA33DD8 -> CMoveHelperClient instance @ 0x887360.
    g_pMoveHelper = reinterpret_cast<IMoveHelper*>(Memory::GetAbsAddress(Memory::FindSignature("client.dll", "48 89 78 68 89 78 70 48 8B 43 10 48 89 78 74 89 78 7C 48 8B 0D") + 18, 3, 7));
    g_pLuaShared = GetInterface<ILuaShared*>("lua_shared.dll", "LUASHARED003");

    g_pGlobalVars = *reinterpret_cast<CGlobalVars**>(Memory::GetAbsAddress(VMT::GetVTable<std::uintptr_t>(g_pClient, 0) + 0x94));
    g_pPrediction = GetInterface<CPrediction*>("client.dll", "VClientPrediction001");
    g_pMovement = GetInterface<IGameMovement*>("client.dll", "GameMovement001");

    g_pSurface = GetInterface<ISurface*>("vguimatsurface.dll", "VGUI_Surface030");

    g_pCVars = GetInterface<CCVar*>("vstdlib.dll", "VEngineCvar007");
    g_pLuaGameCallback = (void*)Memory::FindSignature("client.dll", "40 55 53 57 41 56 41 57 48 8D AC 24 ? ? ? ? 48 81 EC ? ? ? ? 48 8B 05 ? ? ? ? 48 33 C4");
    g_pInput = *reinterpret_cast<CInput**>(Memory::GetAbsAddress(VMT::GetVTable<uintptr_t>(g_pClient, 21) + 0x3F));

    // CL_Move+0x10E is `8B 35 disp32` (mov esi, [rip+disp32], 6 bytes) -> chokedcommands @ engine+0x671A18.
    // instSize must be 6 (not the default 7): with 7 the result was engine+0x671A19, shifting
    // g_pClientState by +1 byte so CClientState::chokedcommands/lastoutgoingcommand read garbage
    // and hkSendNetMsg bailed out without sending clc_Move (player couldn't move).
    void* pChokedCmds = Memory::GetAbsAddress(Memory::FindSignature("engine.dll", "40 55 53 48 8D AC 24 38 F0 FF FF B8 C8 10 00 00 E8 ?? ?? ?? ?? 48 2B E0 0F 29 B4 24 B0 10 00 00") + 0x10E, 2, 6);
    if (!pChokedCmds) {
        Log(LT_ERR, "pChokedCmds is FUCKING NULLPTR");
        bProblem = true;
    }

    g_pClientState = reinterpret_cast<CClientState*>(reinterpret_cast<std::uintptr_t>(pChokedCmds) - offsetof(CClientState, chokedcommands));
    if (!g_pClientState) {
        Log(LT_ERR, "g_pClientState is FUCKING NULLPTR");
        bProblem = true;
    }

    g_pMemAlloc = *reinterpret_cast<IMemAlloc**>(GetProcAddress(GetModuleHandleA("tier0.dll"), "g_pMemAlloc"));
    if (!g_pMemAlloc) {
        Log(LT_ERR, "g_pMemAlloc is FUCKING NULLPTR");
        bProblem = true;
    }


    // lua

    g_rClient = g_pLuaShared->GetLuaInterface(CLIENT);

    uintptr_t LuaLibraries = Memory::FindSignature("client.dll", "48 89 1D ? ? ? ? 40 84 ED");

    if (LuaLibraries) {
        g_pLuaLibraries = *reinterpret_cast<LuaLibraryHolder_t**>(Memory::RelativeToReal(LuaLibraries, 3, 7)); 
    } else { Log(LT_ERR, "LuaLibraries is FUCKING NULLPTR"); bProblem = true; }

    uintptr_t LuaClasses = Memory::FindSignature("client.dll", "48 8B 05 ? ? ? ? 48 85 C0 75 ? 8D 48 20 E8");

    if (LuaClasses) {
        g_pLuaClasses = *reinterpret_cast<LuaClassHolder_t**>(Memory::RelativeToReal(LuaClasses, 3, 7));
    } else { Log(LT_ERR, "LuaClasses is FUCKING NULLPTR"); bProblem = true; }

    if (!bProblem) {
        Log(LT_SCS, "interfaces have been grabbed and no problems occured.. ur good to play now");
    } else {
        Log(LT_ERR, "WOOPSIES! looks like kenny made a little fucky wucky! his module is outdated! please spam dm him for a new one!!!");
    }
   
    printf("\n");
}

inline bool bHasLuaFinished; // has Lua finished doing it's thing?

// Cache


inline bool g_bSendPacket = true;
inline float g_flAccumulateTime = 0.f;
inline float g_floAccumulateTime = 0.f;