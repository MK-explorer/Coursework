#include "game_engine.h"

static GameEngine engine;

extern "C" {
    __declspec(dllexport)
        void game_init() {
        engine.initGame();
    }

    __declspec(dllexport)
        const char* game_get_text() {
        static std::string text;
        text = engine.getLevelText();
        return text.c_str();
    }

    __declspec(dllexport)
        int game_input_char(char c, int pos) {
        return engine.inputChar(c, pos) ? 1 : 0;
    }

    __declspec(dllexport)
        int game_get_errors() {
        return engine.getStats().errors;
    }

    __declspec(dllexport)
        double game_get_accuracy() {
        return engine.getStats().accuracy;
    }

    __declspec(dllexport)
        int game_get_time_left() {
        return engine.getTimeLeft();
    }

    __declspec(dllexport)
        int game_get_state() {
        return (int)engine.getState();
    }

    __declspec(dllexport)
        void game_restart_level() {
        engine.restartLevel();
    }

    __declspec(dllexport)
        void game_next_level() {
        engine.nextLevel();
    }

    //  ДОДАТКОВІ ФУНКЦІЇ 

    __declspec(dllexport)
        int game_get_level() {
        return engine.getCurrentLevelNumber();
    }

    __declspec(dllexport)
        int game_get_max_errors() {
        return engine.getMaxErrors();
    }

    __declspec(dllexport)
        int game_get_combo() {
        return engine.getStats().combo;
    }

    __declspec(dllexport)
        int game_get_max_combo() {
        return engine.getStats().maxCombo;
    }

    __declspec(dllexport)
        int game_get_score() {
        return engine.getStats().score;
    }

    __declspec(dllexport)
        double game_get_wpm() {
        return engine.getStats().wpm;
    }

    __declspec(dllexport)
        int game_get_text_length() {
        return engine.getTextLength();
    }

    __declspec(dllexport)
        void game_update_timer() {
        engine.updateTimer();
    }
}