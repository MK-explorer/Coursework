#ifndef GAME_ENGINE_H
#define GAME_ENGINE_H
#include <string>
#include <vector>
#include <ctime>
#include <queue>
#include <random>

/*  GAME STATE  */
enum class GameState {
    Playing,
    LevelCompleted,
    LevelFailed,
    GameOver
};

/*  STATS  */
struct GameStats {
    int level = 1;
    int errors = 0;
    int combo = 0;
    int maxCombo = 0;
    int score = 0;
    double wpm = 0.0;
    double accuracy = 100.0;
};

/* LEVEL  */
struct Level {
    int levelNumber = 0;
    int maxErrors = 0;
    int timeLimit = 0;
};

/* EVENTS */
enum class GameEvent {
    CorrectChar,
    WrongChar,
    ComboIncreased,
    LevelCompleted,
    LevelFailed
};

/*  ENGINE */
class GameEngine {
private:
    std::vector<Level> levels;
    std::vector<std::string> textPool; // Великий пул текстів
    Level currentLevel;
    std::string levelText;
    GameStats stats;
    GameState state = GameState::Playing;
    int levelIndex = 0;
    int totalChars = 0;
    int correctChars = 0;
    std::time_t startTime = 0;
    std::queue<GameEvent> eventQueue;

    std::mt19937 rng;

    void calculateWPM();
    void calculateAccuracy();
    void calculateScore();
    void generateInfiniteLevels();
    std::string getRandomText();

public:
    GameEngine();
    void initGame();
    void startLevel(int index);
    void restartLevel();
    void nextLevel();
    bool inputChar(char c, int pos);
    void updateTimer();

    bool hasEvent() const;
    GameEvent popEvent();
    GameState getState() const;
    GameStats getStats() const;
    std::string getLevelText() const;
    int getTimeLeft() const;
    int getCurrentLevelNumber() const;
    int getMaxErrors() const;
    int getTextLength() const;
};
#endif