#pragma once
#include "Console.h"

class Box
{
	Position position;
	Size size;
	Colors background;
	Colors foreground;

	CHAR_INFO* savedBuffer;
	CHAR_INFO* boxBuffer;

	void SavedBufferInit();
	void BoxBufferInit();
public:
	Box(Position position,
		Size size,
		Colors background,
		Colors foreground);

	Box(Position position,
		Size size);

	Box();

	void Show();
	void Hide();

};

