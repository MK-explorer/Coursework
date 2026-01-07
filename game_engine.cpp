#include "game_engine.h"
#include <algorithm>
#include <ctime>

GameEngine::GameEngine() : rng(std::random_device{}()) {
    initGame();
}

void GameEngine::initGame() {
    levels.clear();
    textPool.clear();

    // Великий пул текстів для випадкового вибору
    // КАТЕГОРІЯ: ПРОГРАМУВАННЯ (15 текстів) 
    textPool.push_back("The quick brown fox jumps over the lazy dog");
    textPool.push_back("Practice makes perfect in every skill you learn");
    textPool.push_back("Programming is the art of solving problems");
    textPool.push_back("Code is poetry written in logic and algorithms");
    textPool.push_back("Innovation distinguishes leaders from followers");
    textPool.push_back("First solve the problem then write the code");
    textPool.push_back("Make it work make it right make it fast");
    textPool.push_back("Good code is its own best documentation");
    textPool.push_back("Programs must be written for people to read");
    textPool.push_back("Debugging is twice as hard as writing code");
    textPool.push_back("The best error message is the one that never shows up");
    textPool.push_back("Code never lies comments sometimes do");
    textPool.push_back("Think twice code once and test everything");
    textPool.push_back("Real programmers count from zero not one");
    textPool.push_back("Any fool can write code that a computer can understand");

    // КАТЕГОРІЯ: МОТИВАЦІЯ (10 текстів) 
    textPool.push_back("Success is not final failure is not fatal");
    textPool.push_back("Dream big work hard stay focused and surround yourself");
    textPool.push_back("Every expert was once a beginner who never gave up");
    textPool.push_back("The only way to do great work is to love what you do");
    textPool.push_back("Quality is not an act it is a habit you develop");
    textPool.push_back("Learning never exhausts the mind it expands it");
    textPool.push_back("Believe you can and you are halfway there");
    textPool.push_back("The future belongs to those who believe in their dreams");
    textPool.push_back("Strive not to be a success but rather to be of value");
    textPool.push_back("The only impossible journey is the one you never begin");

    //  КАТЕГОРІЯ: ТЕХНОЛОГІЇ (10 текстів) 
    textPool.push_back("Technology is best when it brings people together");
    textPool.push_back("Simplicity is the ultimate sophistication in design");
    textPool.push_back("Artificial intelligence is the new electricity of tomorrow");
    textPool.push_back("The internet is becoming the town square for everyone");
    textPool.push_back("Software is a great combination of artistry and engineering");
    textPool.push_back("The function of good software is to make complex simple");
    textPool.push_back("Data is the new oil in the digital economy");
    textPool.push_back("Cybersecurity is much more than a matter of technology");
    textPool.push_back("Cloud computing has fundamentally changed how we work");
    textPool.push_back("Machine learning algorithms can recognize patterns in data");

    //  КАТЕГОРІЯ: МУДРІСТЬ (10 текстів) 
    textPool.push_back("The journey of a thousand miles begins with one step");
    textPool.push_back("What we think we become so think positive thoughts");
    textPool.push_back("Life is what happens when you are busy making plans");
    textPool.push_back("The way to get started is to quit talking and begin doing");
    textPool.push_back("In the middle of difficulty lies opportunity waiting");
    textPool.push_back("Knowledge is power but enthusiasm pulls the switch");
    textPool.push_back("Life is really simple but we insist on making it complicated");
    textPool.push_back("The most dangerous phrase is we have always done it this way");
    textPool.push_back("Weeks of coding can save you hours of planning ahead");
    textPool.push_back("Talk is cheap show me the code that actually works");

    // КАТЕГОРІЯ: TYPING PRACTICE (15 текстів)
    textPool.push_back("Quick fingers dance across the keyboard with grace");
    textPool.push_back("Speed and accuracy are both important in typing");
    textPool.push_back("Touch typing improves productivity and reduces errors");
    textPool.push_back("Home row keys are the foundation of touch typing");
    textPool.push_back("Rhythm and consistency lead to faster typing speed");
    textPool.push_back("Muscle memory develops through regular practice sessions");
    textPool.push_back("Proper posture and hand position prevent typing injuries");
    textPool.push_back("Professional typists can reach speeds over one hundred words");
    textPool.push_back("Keyboard shortcuts save countless hours of work time");
    textPool.push_back("The QWERTY layout was designed in eighteen seventy four");
    textPool.push_back("Alternative layouts like Dvorak claim to be more efficient");
    textPool.push_back("Mechanical keyboards offer tactile feedback for typists");
    textPool.push_back("Ergonomic keyboards can reduce strain during long sessions");
    textPool.push_back("Split keyboards separate hands into natural positions");
    textPool.push_back("Gaming keyboards often feature customizable RGB lighting effects");

    // Базові рівні
    levels = {
        {1, 8, 60},
        {2, 7, 55},
        {3, 6, 50},
        {4, 5, 45},
        {5, 4, 40},
        {6, 4, 35},
        {7, 3, 30},
        {8, 3, 25},
        {9, 2, 20},
        {10, 2, 15}
    };

    generateInfiniteLevels();
    startLevel(0);
}

void GameEngine::generateInfiniteLevels() {
    // ще 90 рівнів для "нескінченної" гри
    for (int i = 11; i <= 100; i++) {
        Level lvl;
        lvl.levelNumber = i;
        lvl.maxErrors = std::max(1, 3 - (i / 30)); // Поступово зменшую помилки
        lvl.timeLimit = std::max(10, 60 - i / 2);  // Поступово зменшую час
        levels.push_back(lvl);
    }
}

std::string GameEngine::getRandomText() {
    std::uniform_int_distribution<int> dist(0, textPool.size() - 1);
    return textPool[dist(rng)];
}

void GameEngine::startLevel(int index) {
    if (index < 0 || index >= (int)levels.size()) {
        state = GameState::GameOver;
        return;
    }

    levelIndex = index;
    currentLevel = levels[index];
    levelText = getRandomText(); // Випадковий текст

    stats.level = currentLevel.levelNumber;
    stats.errors = 0;
    stats.combo = 0;
    // maxCombo та score зберігаються між рівнями

    totalChars = 0;
    correctChars = 0;
    startTime = std::time(nullptr);
    state = GameState::Playing;
}

void GameEngine::restartLevel() {
    int savedMaxCombo = stats.maxCombo;
    int savedScore = stats.score;
    startLevel(levelIndex);
    stats.maxCombo = savedMaxCombo;
    stats.score = savedScore;
}

void GameEngine::nextLevel() {
    if (levelIndex + 1 >= (int)levels.size()) {
        state = GameState::GameOver;
        return;
    }
    startLevel(levelIndex + 1);
}

bool GameEngine::inputChar(char c, int pos) {
    if (state != GameState::Playing) return false;
    if (pos < 0 || pos >= (int)levelText.size()) return false;

    updateTimer();

    if (getTimeLeft() <= 0) {
        state = GameState::LevelFailed;
        calculateWPM();
        calculateAccuracy();
        return false;
    }

    totalChars++;

    if (c == levelText[pos]) {
        correctChars++;
        stats.combo++;
        stats.maxCombo = std::max(stats.maxCombo, stats.combo);

        // Перевірка завершення рівня
        if (pos == (int)levelText.size() - 1) {
            state = GameState::LevelCompleted;
            calculateWPM();
            calculateAccuracy();
            calculateScore();
        }
        return true;
    }
    else {
        stats.errors++;
        stats.combo = 0;

        // Перевірка провалу рівня
        if (stats.errors >= currentLevel.maxErrors) {
            state = GameState::LevelFailed;
            calculateWPM();
            calculateAccuracy();
        }
        return false;
    }
}

void GameEngine::updateTimer() {
    if (getTimeLeft() <= 0 && state == GameState::Playing) {
        state = GameState::LevelFailed;
        calculateWPM();
        calculateAccuracy();
    }
}

void GameEngine::calculateWPM() {
    double elapsed = difftime(std::time(nullptr), startTime);
    if (elapsed <= 0) elapsed = 1.0;
    stats.wpm = (correctChars / 5.0) / (elapsed / 60.0);
}

void GameEngine::calculateAccuracy() {
    if (totalChars == 0) {
        stats.accuracy = 100.0;
        return;
    }
    stats.accuracy = (double)correctChars / totalChars * 100.0;
}

void GameEngine::calculateScore() {
    int levelBonus = stats.level * 50;
    int comboBonus = stats.maxCombo * 10;
    int accuracyBonus = (int)(stats.accuracy * 5);
    stats.score += levelBonus + comboBonus + accuracyBonus - (stats.errors * 20);
}

bool GameEngine::hasEvent() const {
    return !eventQueue.empty();
}

GameEvent GameEngine::popEvent() {
    GameEvent e = eventQueue.front();
    eventQueue.pop();
    return e;
}

GameState GameEngine::getState() const {
    return state;
}

GameStats GameEngine::getStats() const {
    return stats;
}

std::string GameEngine::getLevelText() const {
    return levelText;
}

int GameEngine::getTimeLeft() const {
    int elapsed = (int)difftime(std::time(nullptr), startTime);
    return std::max(0, currentLevel.timeLimit - elapsed);
}

int GameEngine::getCurrentLevelNumber() const {
    return stats.level;
}

int GameEngine::getMaxErrors() const {
    return currentLevel.maxErrors;
}

int GameEngine::getTextLength() const {
    return (int)levelText.size();
}