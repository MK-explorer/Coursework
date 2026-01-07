#include <iostream>
#include <string>
#include "game_engine.h"

int main() {
    GameEngine engine;
    int pos = 0;

    std::string line;

    while (std::getline(std::cin, line)) {

        if (line == "START") {
            engine.restartLevel();
            pos = 0;
        }
        else if (line.rfind("KEY ", 0) == 0) {
            if (line.size() >= 5) {
                char c = line[4];
                if (engine.inputChar(c, pos)) {
                    pos++;
                }
            }
        }
        else if (line == "SNAPSHOT") {
            GameStats s = engine.getStats();

            std::cout << "{";
            std::cout << "\"state\":" << (int)engine.getState() << ",";
            std::cout << "\"level\":" << s.level << ",";
            std::cout << "\"timeLeft\":" << engine.getTimeLeft() << ",";
            std::cout << "\"errors\":" << s.errors << ",";
            std::cout << "\"combo\":" << s.combo << ",";
            std::cout << "\"wpm\":" << s.wpm << ",";
            std::cout << "\"accuracy\":" << s.accuracy << ",";
            std::cout << "\"position\":" << pos << ",";
            std::cout << "\"text\":\"" << engine.getLevelText() << "\"";
            std::cout << "}" << std::endl;
        }
        else if (line == "EXIT") {
            break;
        }
    }

    return 0;
}
