#pragma once

struct SubScreenMenu;

namespace saves_screen {

void open();
void close();
bool is_open();
void run();
void draw(SubScreenMenu* menu);

}  // namespace saves_screen
