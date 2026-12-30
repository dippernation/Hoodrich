#pragma once
#include "../Vector.h"
#include <cstddef>

#define SIGNONSTATE_NONE		0
#define SIGNONSTATE_CHALLENGE	1
#define SIGNONSTATE_CONNECTED	2
#define SIGNONSTATE_NEW			3
#define SIGNONSTATE_PRESPAWN	4
#define SIGNONSTATE_SPAWN		5
#define SIGNONSTATE_FULL		6
#define SIGNONSTATE_CHANGELEVEL	7

// Offsets verified against engine.dll (12/12/2026):
//   CClientState base = 0x180650E90
//   lastoutgoingcommand = 0x180671A14 (+0x20B84)
//   chokedcommands      = 0x180671A18 (+0x20B88)
//   viewangles          = 0x180671A74 (+0x20BE4)
class CClientState {
	public:
		int m_nDeltaTick;                  // 0x00

		char pad_0001[0x20B80];            // 0x04 .. 0x20B83

		int			lastoutgoingcommand;   // 0x20B84
		int			chokedcommands;        // 0x20B88
		int			last_command_ack;      // 0x20B8C
		int			command_ack;           // 0x20B90
		int			m_nSoundSequence;      // 0x20B94
		bool		ishltv;                // 0x20B98

		char		pad_0002[75];          // 0x20B99 .. 0x20BE3

		Angle		m_angViewAngles;       // 0x20BE4
};

static_assert(offsetof(CClientState, lastoutgoingcommand) == 0x20B84, "CClientState::lastoutgoingcommand");
static_assert(offsetof(CClientState, chokedcommands) == 0x20B88, "CClientState::chokedcommands");
static_assert(offsetof(CClientState, m_angViewAngles) == 0x20BE4, "CClientState::m_angViewAngles");
