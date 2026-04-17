#pragma once

#include <chrono>
#include <vector>
#include <map>
#include <Utils/Math/Vectors/Vector3D.hpp>


namespace Cheat
{
	namespace ESP
	{
		void run();
		void tracerEsp();
		void AddDeathPosition(const Vector3D& position);
	}
}