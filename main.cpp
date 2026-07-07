#include "note_stream.hpp"
#include "beep.hpp"
#include <iostream>
#include <fstream>
#include <cassert>
#include "parser.hpp"

using namespace domiso;

int main() {
    std::ifstream file("data.txt");
    std::string content((std::istreambuf_iterator<char>(file)),
                        std::istreambuf_iterator<char>());

    auto ns = parser(content);

    BeepPlayer bp;
    bp.set_notes(ns);
    bp.play();

    while (getchar() != 'q')
        ;
    return 0;
}
