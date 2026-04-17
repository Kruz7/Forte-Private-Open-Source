#include <Windows.h>
#include <thread>
#include <entryPoint.hpp>
#include <Main/Cheat.hpp>

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR lpCmdLine, int nCmdShow)
{
	std::thread cheatThread(Cheat::C_Start);
	cheatThread.detach();

	//std::thread cheatThread2(Cheat::EntityList);
	//cheatThread2.detach();

	while (true)
	{
		std::this_thread::sleep_for(std::chrono::seconds(1));
	}
}
