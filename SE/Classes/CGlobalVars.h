#pragma once

#include <cstddef>

// CGlobalVars layout of the 12/12/2026 x86-64 GMod build.
// Verified against client.dll code that dereferences g_pGlobalVars (client.dll+0x8802A8, set in
// CHLClient::Init 0x20A2F4 from the r9 argument). All offsets below are direct `(%rax)` accesses:
//   0x00  float  realtime               (standard Source order, not used by this module)
//   0x04  int    framecount             - `movl 0x4(%rax), %r8d`
//   0x08  float  absoluteframetime      - `movss 0x8(%rax)`
//   0x10  double curtime                - `movsd 0x10(%rax)` (it is a double in this build!)
//   0x18  float  frametime              - `movss 0x18(%rax)`
//   0x1C  int    maxClients             - `cmpl $1, 0x1c(%rax)` / `cmpl 0x1c(%rax), %ebx` loops
//   0x20  int    tickcount              - `movl 0x20(%rax), %ecx; movl %ecx, 0x4(%rdi)` in CInput::CreateMove
//   0x28  double interval_per_tick      - `mulsd 0x28(%rax), %xmm0` after `cvtdq2pd` of tickcount (client 0x17DEE8)
//   0x30  float  interpolation_amount   - `movss 0x30(%rax), %xmm1; cvtps2pd; mulsd 0x28(%rcx), %xmm1; addsd` (client 0x1B4AAF)
class CGlobalVars {
	public:
		float	m_flRealTime;              // 0x00
		int		m_iFrameCount;             // 0x04
		float	m_flAbsoluteFrameTime;     // 0x08
		float	m_flAbsoluteFrameStartStdDev; // 0x0C
		double	m_flCurTime;               // 0x10
		float	m_flFrameTime;             // 0x18
		int		m_iMaxClients;             // 0x1C
		int		m_iTickCount;              // 0x20
		int		m_iPad24;                  // 0x24 (padding for the 8-byte aligned double below)
		double	m_flTickInterval;          // 0x28
		float	m_flInterpAmount;          // 0x30
};

static_assert(offsetof(CGlobalVars, m_flRealTime) == 0x00, "m_flRealTime");
static_assert(offsetof(CGlobalVars, m_iFrameCount) == 0x04, "m_iFrameCount");
static_assert(offsetof(CGlobalVars, m_flAbsoluteFrameTime) == 0x08, "m_flAbsoluteFrameTime");
static_assert(offsetof(CGlobalVars, m_flCurTime) == 0x10, "m_flCurTime");
static_assert(offsetof(CGlobalVars, m_flFrameTime) == 0x18, "m_flFrameTime");
static_assert(offsetof(CGlobalVars, m_iMaxClients) == 0x1C, "m_iMaxClients");
static_assert(offsetof(CGlobalVars, m_iTickCount) == 0x20, "m_iTickCount");
static_assert(offsetof(CGlobalVars, m_flTickInterval) == 0x28, "m_flTickInterval");
static_assert(offsetof(CGlobalVars, m_flInterpAmount) == 0x30, "m_flInterpAmount");
