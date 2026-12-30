#pragma once

#include <cstdint>

#include "Vector.h"
#include "Interfaces/IMovement.h"

class CUserCmd;
class Prediction {
	public:
		Prediction();
		~Prediction() = default;

		float GetServerTime(CUserCmd* cmd = nullptr) const;

		void Predict(CUserCmd* cmd);
		void Stop();

	private:
		CMoveData m_MoveData;

		double m_flOldCurTime;   // CGlobalVars::m_flCurTime is a double in the x64 build
		float m_flOldFrameTime;  // CGlobalVars::m_flFrameTime is a float

		int* m_iPredictionRandomSeed;
};

inline Prediction EnginePrediction;
