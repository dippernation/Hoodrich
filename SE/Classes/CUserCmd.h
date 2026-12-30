#pragma once
#include "../Vector.h"
#include "../Interfaces/CRC32.h"
#include <vcruntime_string.h>
#include <cstdint>
#include <cstddef>

// Layout verified against client.dll (12/12/2026):
//   CUserCmd::Reset          @ 0x25B310 (zeroes word at 0x3D, 0x40..0x4B, 0x4C..0x13B)
//   CInput::CreateMove       @ 0x276100 (stride 0x13C)
//   CInput::GetUserCmd       @ 0x2770A0 (m_pCommands[seq % 90], 0x13C stride)
//   CInput::EncodeUserCmdToBuffer @ 0x276620 (m_pCommands, 0x13C stride)
//   CUserCmd::GetChecksum    @ 0x276F10 (exact field order below)
//   C_GMOD_Player netvar     m_bIsTyping @ 0x38AF -> copied to usercmd+0x36
class CUserCmd {
	public:
		CUserCmd() {
			Reset();
		}

		void Reset() {
			memset(this, 0, sizeof(CUserCmd));
		}

		int m_iCommandNumber;              // 0x00
		int m_iTickCount;                  // 0x04
		Angle m_angViewAngles;             // 0x08
		float m_flForwardMove;             // 0x14
		float m_flSideMove;                // 0x18
		float m_flUpMove;                  // 0x1C
		int m_iButtons;                    // 0x20
		int m_iWeaponSelect;               // 0x24
		int m_iWeaponSubType;              // 0x28
		int m_iRandomSeed;                 // 0x2C
		short m_shMouseX;                  // 0x30
		short m_shMouseY;                  // 0x32
		bool m_bHasBeenPredicted;          // 0x34
		unsigned char m_chImpulse;         // 0x35
		bool m_bIsTyping;                  // 0x36
		bool m_bForced;                    // 0x37
		char m_chButtonsPressed[5];        // 0x38
		signed char ScrollWheelSpeed;      // 0x3D
		bool m_bContext;                   // 0x3E
		char m_chPad;                      // 0x3F
		Vector m_vecContext;               // 0x40
		Vector m_vecMotionSensorPositions[20]; // 0x4C (0xF0 bytes)

		CRC32_t GetChecksum() {
			CRC32_t checksum;

			CRC32::Init(&checksum);

			CRC32::ProcessBuffer(&checksum, &m_iCommandNumber, sizeof(m_iCommandNumber));   // +0x00
			CRC32::ProcessBuffer(&checksum, &m_iTickCount, sizeof(m_iTickCount));           // +0x04
			CRC32::ProcessBuffer(&checksum, &m_angViewAngles, sizeof(m_angViewAngles));     // +0x08
			CRC32::ProcessBuffer(&checksum, &m_flForwardMove, sizeof(m_flForwardMove));     // +0x14
			CRC32::ProcessBuffer(&checksum, &m_flSideMove, sizeof(m_flSideMove));           // +0x18
			CRC32::ProcessBuffer(&checksum, &m_flUpMove, sizeof(m_flUpMove));               // +0x1C
			CRC32::ProcessBuffer(&checksum, &m_iButtons, sizeof(m_iButtons));               // +0x20
			CRC32::ProcessBuffer(&checksum, &m_chImpulse, sizeof(m_chImpulse));             // +0x35
			CRC32::ProcessBuffer(&checksum, &m_iWeaponSelect, sizeof(m_iWeaponSelect));     // +0x24
			CRC32::ProcessBuffer(&checksum, &m_iWeaponSubType, sizeof(m_iWeaponSubType));   // +0x28
			CRC32::ProcessBuffer(&checksum, &m_iRandomSeed, sizeof(m_iRandomSeed));         // +0x2C
			CRC32::ProcessBuffer(&checksum, &m_shMouseX, sizeof(m_shMouseX));               // +0x30
			CRC32::ProcessBuffer(&checksum, &m_shMouseY, sizeof(m_shMouseY));               // +0x32
			CRC32::ProcessBuffer(&checksum, &ScrollWheelSpeed, sizeof(ScrollWheelSpeed));   // +0x3D

			CRC32::Final(&checksum);

			return checksum;
		}
};

static_assert(sizeof(CUserCmd) == 0x13C, "CUserCmd size mismatch");
static_assert(offsetof(CUserCmd, m_iCommandNumber) == 0x00, "m_iCommandNumber");
static_assert(offsetof(CUserCmd, m_iTickCount) == 0x04, "m_iTickCount");
static_assert(offsetof(CUserCmd, m_angViewAngles) == 0x08, "m_angViewAngles");
static_assert(offsetof(CUserCmd, m_flForwardMove) == 0x14, "m_flForwardMove");
static_assert(offsetof(CUserCmd, m_flSideMove) == 0x18, "m_flSideMove");
static_assert(offsetof(CUserCmd, m_flUpMove) == 0x1C, "m_flUpMove");
static_assert(offsetof(CUserCmd, m_iButtons) == 0x20, "m_iButtons");
static_assert(offsetof(CUserCmd, m_iWeaponSelect) == 0x24, "m_iWeaponSelect");
static_assert(offsetof(CUserCmd, m_iWeaponSubType) == 0x28, "m_iWeaponSubType");
static_assert(offsetof(CUserCmd, m_iRandomSeed) == 0x2C, "m_iRandomSeed");
static_assert(offsetof(CUserCmd, m_shMouseX) == 0x30, "m_shMouseX");
static_assert(offsetof(CUserCmd, m_shMouseY) == 0x32, "m_shMouseY");
static_assert(offsetof(CUserCmd, m_bHasBeenPredicted) == 0x34, "m_bHasBeenPredicted");
static_assert(offsetof(CUserCmd, m_chImpulse) == 0x35, "m_chImpulse");
static_assert(offsetof(CUserCmd, m_bIsTyping) == 0x36, "m_bIsTyping");
static_assert(offsetof(CUserCmd, m_bForced) == 0x37, "m_bForced");
static_assert(offsetof(CUserCmd, m_chButtonsPressed) == 0x38, "m_chButtonsPressed");
static_assert(offsetof(CUserCmd, ScrollWheelSpeed) == 0x3D, "ScrollWheelSpeed");
static_assert(offsetof(CUserCmd, m_bContext) == 0x3E, "m_bContext");
static_assert(offsetof(CUserCmd, m_vecContext) == 0x40, "m_vecContext");
static_assert(offsetof(CUserCmd, m_vecMotionSensorPositions) == 0x4C, "m_vecMotionSensorPositions");
