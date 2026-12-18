#include <iostream>
#include "Box.h"

int main()
{
    //Console::SetPosition({ 5, 10 });
    //Console::SetForegroud(Colors::LightMagenta);
    //Console::SetBackground(Colors::White);
    //
    //Console::Write("Привет");

    Box box({ 5, 15 }, { 20, 5 });
    Console::GetKey();

    box.Show();
    Console::GetKey();

}
