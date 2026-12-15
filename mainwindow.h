#pragma once

#include <QMainWindow>
#include <QStackedWidget>
#include <QGridLayout>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QHBoxLayout>
#include <QFrame>
#include <QListWidget>
#include <QTimer>
#include <QEvent>

#include <memory>
#include <optional>
#include <utility>
#include <vector>

#include "BoardGame_Framework.h"
#include "Memory_Game.h"
#include "infinte_XO.h"
#include "SUS.h"
#include "Diamond_Game.h"
#include "FiveByFive_Game.h"
#include "Misere_Game.h"
#include "Numerical_Game.h"
#include "WordBoard_Game.h"
#include "Fourinarow.h"
#include "FourByFour_Game.h"
#include "Pyramid_Game.h"

enum class GameId {
    MemoryXO,
    InfiniteXO,
    SUS,
    Misere,
    Diamond,
    Numerical,
    FiveByFive,
    Word,
    FourInARow,
    FourByFour,
    Pyramid
};

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private slots:
    void onGameSelected(GameId id);
    void onStartGameClicked();
    void onCellClicked(int r, int c);
    void onSymbolButtonClicked(char sym);
    void onAiTurnTimeout();
    void onClockTick();
    void onBackToMenuClicked();

private:
    void applyModernTheme();
    void switchPageWithFade(QWidget* targetPage);
    void buildMenuPage();
    void buildSetupPage();
    void buildArenaPage();

    void rebuildBoardGrid();
    void rebuildSymbolTray();
    void refreshBoardUI();
    void checkPostMoveState(int lastR, int lastC, char lastSym, const std::string& moverName);
    bool isPlayableCell(int r, int c) const;
    bool isValidTargetHint(int r, int c) const;

    // Navigation stack
    QStackedWidget* stack = nullptr;
    QWidget* menuPage = nullptr;
    QWidget* setupPage = nullptr;
    QWidget* arenaPage = nullptr;

    // Setup page controls
    QLabel* setupTitleLabel = nullptr;
    QLineEdit* p1NameEdit = nullptr;
    QComboBox* p1TypeCombo = nullptr;
    QLineEdit* p2NameEdit = nullptr;
    QComboBox* p2TypeCombo = nullptr;

    // Arena page controls
    QLabel* arenaTitleLabel = nullptr;
    QLabel* sessionScoreLabel = nullptr;
    QLabel* statusLabel = nullptr;
    QLabel* extraScoreLabel = nullptr;
    QLabel* clockLabel = nullptr;
    QWidget* boardContainer = nullptr;
    QGridLayout* boardGrid = nullptr;
    QWidget* trayContainer = nullptr;
    QHBoxLayout* trayLayout = nullptr;
    QListWidget* moveLogList = nullptr;

    // In-window Winner / Game Over Banner
    QFrame* resultBanner = nullptr;
    QLabel* resultTitleLabel = nullptr;
    QLabel* resultSubLabel = nullptr;

    // Active game state
    GameId currentGame = GameId::InfiniteXO;
    std::shared_ptr<bgf::Board<char>> board;
    std::unique_ptr<bgf::GameEngine<char>> engine;
    std::vector<std::vector<QPushButton*>> cellButtons;

    // Timers & session stats
    QTimer* matchClockTimer = nullptr;
    int elapsedSeconds = 0;
    int p1Wins = 0;
    int p2Wins = 0;
    int draws = 0;

    // Interactive highlights & move state
    std::optional<std::pair<int, int>> selectedOrigin;
    std::optional<std::pair<int, int>> lastMoveCell;
    int hoveredCol = -1;
    char selectedCustomSymbol = '\0';
    int currentTurnIndex = 0;
};
