#include "Box.h"

void Box::SavedBufferInit()
{
	COORD bufferSize{ size.Width, size.Height };
	COORD bufferPosition{ 0, 0 };
	SMALL_RECT readRegion{
		position.Column,
		position.Row,
		position.Column + size.Width,
		position.Row + size.Height
	};

	bool success = ReadConsoleOutputA(
		Console::HandleOutput(),
		savedBuffer,
		bufferSize,
		bufferPosition,
		&readRegion);
}

void Box::BoxBufferInit()
{
	WORD attribute = (WORD)background << 4 | (WORD)foreground;

	for (int i{}; i < size.Width * size.Height; i++)
	{
		boxBuffer->Char.UnicodeChar = (WCHAR)Chars::Space;
		boxBuffer->Attributes = attribute;
	}
}

Box::Box(Position position,
	Size size,
	Colors background,
	Colors foreground)
	: position{ position },
	size{ size },
	background{ background },
	foreground{ foreground }
{
	boxBuffer = new CHAR_INFO[size.Width * size.Height]{};
	savedBuffer = new CHAR_INFO[size.Width * size.Height]{};

	BoxBufferInit();
}

Box::Box(Position position, Size size)
	: Box(position, size, Colors::Blue, Colors::White){}

Box::Box() : Box({0, 0}, {1, 1}){}

void Box::Show()
{
	COORD bufferSize{ size.Width, size.Height };
	COORD bufferPosition{ 0, 0 };
	SMALL_RECT readRegion{
		position.Column,
		position.Row,
		position.Column + size.Width,
		position.Row + size.Height
	};

	SavedBufferInit();

	WriteConsoleOutputA(
		Console::HandleOutput(),
		boxBuffer,
		bufferSize,
		bufferPosition,
		&readRegion);
}
