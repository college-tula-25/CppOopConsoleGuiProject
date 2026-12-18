// Console.h

#pragma once
#include <Windows.h>
#include <string>
#include <conio.h>

#include "Types.h"

static class Console
{
	static HANDLE handleOutput;
	static HANDLE handleInput;

public:
	static HANDLE HandleOutput();

	static void SetPosition(Position position);
	static Position GetPosition();

	static void SetBackground(Colors color);
	static Colors GetBackground();

	static void SetForegroud(Colors color);
	static Colors GetForeground();

	static void Write(std::string str);
	static void WriteLine(std::string str);

	static int GetKey();
	static int KeyPressed();

	static void Clear();
};


