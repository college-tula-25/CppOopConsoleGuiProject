// Console.cpp

#include "Console.h"

HANDLE Console::handleOutput = GetStdHandle(STD_OUTPUT_HANDLE);
HANDLE Console::handleInput = GetStdHandle(STD_INPUT_HANDLE);

HANDLE Console::HandleOutput()
{
	return handleOutput;
}

void Console::SetPosition(Position position)
{
	//COORD coord;
	//coord.X = position.Column;
	//coord.Y = position.Row;
	SetConsoleCursorPosition(handleOutput, {(short)position.Column, (short)position.Row});
}

Position Console::GetPosition()
{
	CONSOLE_SCREEN_BUFFER_INFO info;
	GetConsoleScreenBufferInfo(handleOutput, &info);

	return { info.dwCursorPosition.Y, info.dwCursorPosition.X };
}

void Console::SetBackground(Colors color)
{
	WORD foreColor = (WORD)GetForeground();
	WORD backColor = (WORD)color << 4;
	SetConsoleTextAttribute(handleOutput, backColor | foreColor);
}

Colors Console::GetBackground()
{
	CONSOLE_SCREEN_BUFFER_INFO info;
	GetConsoleScreenBufferInfo(handleOutput, &info);

	return (Colors)((info.wAttributes & 0xF0) >> 4);
}

void Console::SetForegroud(Colors color)
{
	WORD foreColor = (WORD)color;
	WORD backColor = (WORD)GetBackground();
	SetConsoleTextAttribute(handleOutput, foreColor | (backColor << 4));
}

Colors Console::GetForeground()
{
	CONSOLE_SCREEN_BUFFER_INFO info;
	GetConsoleScreenBufferInfo(handleOutput, &info);

	return (Colors)(info.wAttributes & 0xF);
}

void Console::Write(std::string str)
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	LPDWORD bytes{};
	WriteConsoleA(handleOutput, str.c_str(), str.length(), bytes, nullptr);
}

void Console::WriteLine(std::string str)
{
	Write(str + "\n");
}

int Console::GetKey()
{
	int key{ _getch() };
	if (key == 0 || key == 0xE0)
		key = _getch();
	return key;
}

int Console::KeyPressed()
{
	return _kbhit();
}

void Console::Clear()
{
	system("cls");
}
