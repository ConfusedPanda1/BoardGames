#include "mainwindow.h"

#include <QVBoxLayout>
#include <QFormLayout>
#include <QFont>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("Board Games Suite");
    resize(1020, 760);

    applyModernTheme();

    matchClockTimer = new QTimer(this);
    connect(matchClockTimer, &QTimer::timeout, this, &MainWindow::onClockTick);

    stack = new QStackedWidget(this);
    setCentralWidget(stack);

    buildMenuPage();
    buildSetupPage();
    buildArenaPage();

    stack->setCurrentWidget(menuPage);
}

// ==========================================
// SMOOTH OPACITY FADE BETWEEN PAGES
// ==========================================
void MainWindow::switchPageWithFade(QWidget* targetPage) {
    stack->setCurrentWidget(targetPage);

    auto* effect = new QGraphicsOpacityEffect(targetPage);
    targetPage->setGraphicsEffect(effect);

    auto* anim = new QPropertyAnimation(effect, "opacity", this);
    anim->setDuration(220);
    anim->setStartValue(0.25);
    anim->setEndValue(1.0);
    anim->setEasingCurve(QEasingCurve::OutCubic);

    connect(anim, &QPropertyAnimation::finished, targetPage, [targetPage]() {
        targetPage->setGraphicsEffect(nullptr);
    });
    anim->start(QAbstractAnimation::DeleteWhenStopped);
}

// ==========================================
// GLOBAL MODERN DARK THEME
// ==========================================
void MainWindow::applyModernTheme() {
    setStyleSheet(R"(
        QMainWindow, QWidget {
            background-color: #0b1120;
            color: #f8fafc;
            font-family: "Segoe UI", "Inter", sans-serif;
        }
        QLineEdit, QComboBox {
            background-color: #1e293b;
            border: 1px solid #334155;
            border-radius: 8px;
            padding: 8px 12px;
            font-size: 14px;
            color: #f8fafc;
        }
        QLineEdit:focus, QComboBox:focus {
            border: 1px solid #38bdf8;
        }
        QComboBox QAbstractItemView {
            background-color: #1e293b;
            color: #f8fafc;
            selection-background-color: #0284c7;
        }
        QPushButton#NavBtn {
            background-color: #1e293b;
            border: 1px solid #334155;
            border-radius: 10px;
            padding: 10px 20px;
            font-size: 14px;
            font-weight: 600;
            color: #e2e8f0;
        }
        QPushButton#NavBtn:hover {
            background-color: #334155;
            border-color: #475569;
        }
        QPushButton#PrimaryBtn {
            background-color: #0284c7;
            border: none;
            border-radius: 10px;
            padding: 10px 24px;
            font-size: 14px;
            font-weight: 700;
            color: #ffffff;
        }
        QPushButton#PrimaryBtn:hover {
            background-color: #0ea5e9;
        }
        QListWidget {
            background-color: #111827;
            border: 1px solid #1f2937;
            border-radius: 12px;
            padding: 8px;
            font-size: 13px;
            color: #cbd5e1;
        }
        QListWidget::item {
            padding: 6px 8px;
            border-bottom: 1px solid #1f2937;
        }
    )");
}

// ==========================================
// PAGE 0: GAME LAUNCHER MENU
// ==========================================
void MainWindow::buildMenuPage() {
    menuPage = new QWidget(this);
    auto* mainLayout = new QVBoxLayout(menuPage);
    mainLayout->setContentsMargins(44, 32, 44, 32);
    mainLayout->setSpacing(18);

    auto* title = new QLabel("Board Games Arena", menuPage);
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("font-size: 30px; font-weight: 800; color: #f8fafc; letter-spacing: 0.6px;");
    mainLayout->addWidget(title);

    auto* subtitle = new QLabel("11 Classic & Variant Strategy Games • Select a Mode", menuPage);
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setStyleSheet("font-size: 14px; color: #94a3b8; margin-bottom: 6px;");
    mainLayout->addWidget(subtitle);

    auto* grid = new QGridLayout();
    grid->setSpacing(14);

    struct GameEntry { QString name; QString tag; GameId id; };
    const std::vector<GameEntry> games = {
        {"Memory Tic-Tac-Toe",    "Hidden Marks • 3×3",      GameId::MemoryXO},
        {"Infinite Tic-Tac-Toe",  "FIFO Queue • 3×3",        GameId::InfiniteXO},
        {"SUS",                   "Word Points • 3×3",       GameId::SUS},
        {"Misère Tic-Tac-Toe",    "Reverse Win • 3×3",       GameId::Misere},
        {"Diamond Tic-Tac-Toe",   "3+4 Lines • 7×7",         GameId::Diamond},
        {"Numerical Tic-Tac-Toe", "Sum to 15 • 3×3",         GameId::Numerical},
        {"5×5 Tic-Tac-Toe",       "Most 3-in-a-Row • 5×5",   GameId::FiveByFive},
        {"Word Tic-Tac-Toe",      "Dictionary • 3×3",        GameId::Word},
        {"Four-in-a-Row",         "Gravity Drop • 6×7",      GameId::FourInARow},
        {"4×4 Moving XO",         "Adjacent Slide • 4×4",    GameId::FourByFour},
        {"Pyramid Tic-Tac-Toe",   "3-Tier Pyramid",          GameId::Pyramid}
    };

    for (int i = 0; i < static_cast<int>(games.size()); ++i) {
        auto* btn = new QPushButton(games[i].name + "\n" + games[i].tag, menuPage);
        btn->setMinimumHeight(64);
        btn->setCursor(Qt::PointingHandCursor);
        btn->setStyleSheet(R"(
            QPushButton {
                background-color: #162033;
                border: 1px solid #26354d;
                border-radius: 14px;
                padding: 12px 18px;
                font-size: 14px;
                font-weight: 700;
                color: #f1f5f9;
                text-align: left;
            }
            QPushButton:hover {
                background-color: #1e2d47;
                border: 1px solid #38bdf8;
                color: #38bdf8;
            }
            QPushButton:pressed {
                background-color: #0f172a;
            }
        )");

        GameId id = games[i].id;
        connect(btn, &QPushButton::clicked, this, [this, id]() {
            onGameSelected(id);
        });
        grid->addWidget(btn, i / 2, i % 2);
    }

    mainLayout->addLayout(grid);
    stack->addWidget(menuPage);
}

// ==========================================
// PAGE 1: PLAYER CONFIGURATION CARD
// ==========================================
void MainWindow::buildSetupPage() {
    setupPage = new QWidget(this);
    auto* outerLayout = new QVBoxLayout(setupPage);
    outerLayout->setAlignment(Qt::AlignCenter);

    auto* card = new QFrame(setupPage);
    card->setFixedWidth(460);
    card->setStyleSheet(R"(
        QFrame {
            background-color: #162033;
            border: 1px solid #26354d;
            border-radius: 18px;
        }
        QLabel {
            background: transparent;
            border: none;
        }
    )");

    auto* cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(34, 30, 34, 30);
    cardLayout->setSpacing(18);

    setupTitleLabel = new QLabel("Configure Match", card);
    setupTitleLabel->setAlignment(Qt::AlignCenter);
    setupTitleLabel->setStyleSheet("font-size: 22px; font-weight: 800; color: #f8fafc;");
    cardLayout->addWidget(setupTitleLabel);

    auto* form = new QFormLayout();
    form->setSpacing(12);

    p1NameEdit = new QLineEdit("Player 1", card);
    p1TypeCombo = new QComboBox(card);
    p1TypeCombo->addItems({"Human", "Random Computer"});

    p2NameEdit = new QLineEdit("Player 2", card);
    p2TypeCombo = new QComboBox(card);
    p2TypeCombo->addItems({"Human", "Random Computer"});

    form->addRow("Player 1 Name:", p1NameEdit);
    form->addRow("Player 1 Type:", p1TypeCombo);
    form->addRow("Player 2 Name:", p2NameEdit);
    form->addRow("Player 2 Type:", p2TypeCombo);
    cardLayout->addLayout(form);

    auto* btnRow = new QHBoxLayout();
    btnRow->setSpacing(12);
    auto* backBtn = new QPushButton("Back", card);
    backBtn->setObjectName("NavBtn");
    backBtn->setCursor(Qt::PointingHandCursor);

    auto* startBtn = new QPushButton("Start Match", card);
    startBtn->setObjectName("PrimaryBtn");
    startBtn->setCursor(Qt::PointingHandCursor);

    connect(backBtn, &QPushButton::clicked, this, &MainWindow::onBackToMenuClicked);
    connect(startBtn, &QPushButton::clicked, this, &MainWindow::onStartGameClicked);

    btnRow->addWidget(backBtn);
    btnRow->addWidget(startBtn);
    cardLayout->addLayout(btnRow);

    outerLayout->addWidget(card);
    stack->addWidget(setupPage);
}

// ==========================================
// PAGE 2: ACTIVE GAME ARENA + TELEMETRY SIDEBAR
// ==========================================
void MainWindow::buildArenaPage() {
    arenaPage = new QWidget(this);
    auto* rootLayout = new QVBoxLayout(arenaPage);
    rootLayout->setContentsMargins(24, 18, 24, 18);
    rootLayout->setSpacing(12);

    // Top Header Bar (Title + Session Tally + Clock)
    auto* headerBar = new QHBoxLayout();
    arenaTitleLabel = new QLabel(arenaPage);
    arenaTitleLabel->setStyleSheet("font-size: 22px; font-weight: 800; color: #f8fafc;");

    sessionScoreLabel = new QLabel("Series — P1: 0  •  Draws: 0  •  P2: 0", arenaPage);
    sessionScoreLabel->setStyleSheet(
        "background-color: #162033; border: 1px solid #26354d; border-radius: 10px;"
        "padding: 6px 14px; font-size: 13px; font-weight: 700; color: #cbd5e1;"
        );

    clockLabel = new QLabel("00:00", arenaPage);
    clockLabel->setStyleSheet(
        "background-color: #162033; border: 1px solid #26354d; border-radius: 10px;"
        "padding: 6px 14px; font-size: 14px; font-weight: 800; color: #38bdf8;"
        );

    headerBar->addWidget(arenaTitleLabel);
    headerBar->addStretch();
    headerBar->addWidget(sessionScoreLabel);
    headerBar->addWidget(clockLabel);
    rootLayout->addLayout(headerBar);

    // Center Split: Left = Board & Turn Controls | Right = Live Move History Sidebar
    auto* splitRow = new QHBoxLayout();
    splitRow->setSpacing(18);

    auto* leftCol = new QVBoxLayout();
    leftCol->setSpacing(10);

    statusLabel = new QLabel(arenaPage);
    statusLabel->setAlignment(Qt::AlignCenter);
    statusLabel->setStyleSheet(
        "background-color: #162033; border: 1px solid #26354d; border-radius: 10px;"
        "padding: 9px 16px; font-size: 15px; font-weight: 700; color: #38bdf8;"
        );
    leftCol->addWidget(statusLabel);

    extraScoreLabel = new QLabel(arenaPage);
    extraScoreLabel->setAlignment(Qt::AlignCenter);
    extraScoreLabel->setStyleSheet(
        "background-color: #14532d; border: 1px solid #166534; border-radius: 8px;"
        "padding: 6px 14px; font-size: 14px; font-weight: 700; color: #86efac;"
        );
    extraScoreLabel->setVisible(false);
    leftCol->addWidget(extraScoreLabel);

    // In-window Winner / Draw Notification Banner
    resultBanner = new QFrame(arenaPage);
    resultBanner->setVisible(false);
    auto* bannerLayout = new QVBoxLayout(resultBanner);
    bannerLayout->setSpacing(4);

    resultTitleLabel = new QLabel("Winner!", resultBanner);
    resultTitleLabel->setAlignment(Qt::AlignCenter);
    resultTitleLabel->setStyleSheet("font-size: 20px; font-weight: 800; color: #fbbf24;");

    resultSubLabel = new QLabel("", resultBanner);
    resultSubLabel->setAlignment(Qt::AlignCenter);
    resultSubLabel->setStyleSheet("font-size: 13px; color: #cbd5e1;");

    bannerLayout->addWidget(resultTitleLabel);
    bannerLayout->addWidget(resultSubLabel);
    leftCol->addWidget(resultBanner);

    // Board Grid Container
    boardContainer = new QWidget(arenaPage);
    boardGrid = new QGridLayout(boardContainer);
    boardGrid->setSpacing(8);
    boardGrid->setAlignment(Qt::AlignCenter);
    leftCol->addWidget(boardContainer, 1);

    // Symbol Tray (Numerical / Word)
    trayContainer = new QWidget(arenaPage);
    trayLayout = new QHBoxLayout(trayContainer);
    trayLayout->setAlignment(Qt::AlignCenter);
    trayLayout->setSpacing(4);
    trayContainer->setVisible(false);
    leftCol->addWidget(trayContainer);

    splitRow->addLayout(leftCol, 3);

    // Right Sidebar: Live Move Feed
    auto* sideCard = new QFrame(arenaPage);
    sideCard->setFixedWidth(250);
    sideCard->setStyleSheet(R"(
        QFrame {
            background-color: #162033;
            border: 1px solid #26354d;
            border-radius: 14px;
        }
        QLabel {
            background: transparent;
            border: none;
        }
    )");
    auto* sideLayout = new QVBoxLayout(sideCard);
    sideLayout->setContentsMargins(14, 14, 14, 14);
    sideLayout->setSpacing(8);

    auto* logHeader = new QLabel("Move History", sideCard);
    logHeader->setStyleSheet("font-size: 15px; font-weight: 800; color: #f8fafc;");
    sideLayout->addWidget(logHeader);

    moveLogList = new QListWidget(sideCard);
    sideLayout->addWidget(moveLogList, 1);

    splitRow->addWidget(sideCard, 1);
    rootLayout->addLayout(splitRow, 1);

    // Bottom Navigation Bar
    auto* bottomRow = new QHBoxLayout();
    bottomRow->setSpacing(12);

    auto* menuBtn = new QPushButton("Back to Menu", arenaPage);
    menuBtn->setObjectName("NavBtn");
    menuBtn->setCursor(Qt::PointingHandCursor);

    auto* restartBtn = new QPushButton("Play Again", arenaPage);
    restartBtn->setObjectName("PrimaryBtn");
    restartBtn->setCursor(Qt::PointingHandCursor);

    connect(menuBtn, &QPushButton::clicked, this, &MainWindow::onBackToMenuClicked);
    connect(restartBtn, &QPushButton::clicked, this, &MainWindow::onStartGameClicked);

    bottomRow->addWidget(menuBtn);
    bottomRow->addWidget(restartBtn);
    rootLayout->addLayout(bottomRow);

    stack->addWidget(arenaPage);
}

// ==========================================
// HOVER PREVIEW FILTER (FOUR-IN-A-ROW COLUMN GUIDE)
// ==========================================
bool MainWindow::eventFilter(QObject* watched, QEvent* event) {
    if (currentGame == GameId::FourInARow) {
        if (event->type() == QEvent::Enter) {
            if (auto* btn = qobject_cast<QPushButton*>(watched)) {
                hoveredCol = btn->property("col").toInt();
                refreshBoardUI();
            }
        } else if (event->type() == QEvent::Leave) {
            hoveredCol = -1;
            refreshBoardUI();
        }
    }
    return QMainWindow::eventFilter(watched, event);
}

// ==========================================
// GAME INITIALIZATION
// ==========================================
void MainWindow::onGameSelected(GameId id) {
    if (currentGame != id) {
        p1Wins = 0;
        p2Wins = 0;
        draws = 0;
    }
    currentGame = id;
    switchPageWithFade(setupPage);
}

void MainWindow::onStartGameClicked() {
    selectedOrigin.reset();
    lastMoveCell.reset();
    hoveredCol = -1;
    selectedCustomSymbol = '\0';
    currentTurnIndex = 0;
    resultBanner->setVisible(false);
    moveLogList->clear();

    elapsedSeconds = 0;
    clockLabel->setText("00:00");
    matchClockTimer->start(1000);

    char sym1 = 'X';
    char sym2 = 'O';
    QString title;

    switch (currentGame) {
    case GameId::MemoryXO:   board = std::make_shared<MemoryBoard>();     title = "Memory Tic-Tac-Toe"; break;
    case GameId::InfiniteXO: board = std::make_shared<infiniteXOBoard>(); title = "Infinite Tic-Tac-Toe"; break;
    case GameId::SUS:        board = std::make_shared<SUSBoard>();        title = "SUS"; sym1 = 'S'; sym2 = 'U'; break;
    case GameId::Misere:     board = std::make_shared<MisereBoard>();     title = "Misère Tic-Tac-Toe"; break;
    case GameId::Diamond:    board = std::make_shared<DiamondBoard>();    title = "Diamond Tic-Tac-Toe"; break;
    case GameId::Numerical:  board = std::make_shared<NumericalBoard>();  title = "Numerical Tic-Tac-Toe"; sym1 = '1'; sym2 = '2'; break;
    case GameId::FiveByFive: board = std::make_shared<FiveByFiveBoard>(); title = "5×5 Tic-Tac-Toe"; break;
    case GameId::Word:       board = std::make_shared<WordBoard>();       title = "Word Tic-Tac-Toe"; break;
    case GameId::FourInARow: board = std::make_shared<FourinarowBoard>(); title = "Four-in-a-Row"; break;
    case GameId::FourByFour: board = std::make_shared<FourByFourBoard>(); title = "4×4 Moving XO"; break;
    case GameId::Pyramid:    board = std::make_shared<PyramidBoard>();    title = "Pyramid Tic-Tac-Toe"; break;
    }

    arenaTitleLabel->setText(title);
    sessionScoreLabel->setText(QString("Series — P1: %1  •  Draws: %2  •  P2: %3")
                                   .arg(p1Wins).arg(draws).arg(p2Wins));

    auto makePlayer = [](const QString& rawName, const QString& fallback, char sym, int typeIdx) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = rawName.trimmed().isEmpty() ? fallback.toStdString() : rawName.trimmed().toStdString();
        if (typeIdx == 1) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, sym);
        }
        return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
    };

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players = {
        makePlayer(p1NameEdit->text(), "Player 1", sym1, p1TypeCombo->currentIndex()),
        makePlayer(p2NameEdit->text(), "Player 2", sym2, p2TypeCombo->currentIndex())
    };

    engine = std::make_unique<bgf::GameEngine<char>>(board, players, nullptr);

    rebuildBoardGrid();
    rebuildSymbolTray();
    refreshBoardUI();

    switchPageWithFade(arenaPage);

    if (engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
        QTimer::singleShot(350, this, &MainWindow::onAiTurnTimeout);
    }
}

void MainWindow::onClockTick() {
    ++elapsedSeconds;
    int mins = elapsedSeconds / 60;
    int secs = elapsedSeconds % 60;
    clockLabel->setText(QString("%1:%2")
                            .arg(mins, 2, 10, QChar('0'))
                            .arg(secs, 2, 10, QChar('0')));
}

// ==========================================
// DYNAMIC GRID & TRAY GENERATION
// ==========================================
bool MainWindow::isPlayableCell(int r, int c) const {
    if (currentGame == GameId::Diamond) {
        return DiamondBoard::is_diamond_cell(r, c);
    }
    if (currentGame == GameId::Pyramid) {
        int mid = board->get_columns() / 2;
        return std::abs(c - mid) <= r;
    }
    return true;
}

bool MainWindow::isValidTargetHint(int r, int c) const {
    if (!engine || engine->get_status() != bgf::GameStatus::IN_PROGRESS) return false;

    // 4x4 Moving XO: highlight adjacent empty squares when a piece is selected
    if (currentGame == GameId::FourByFour && selectedOrigin.has_value()) {
        int dr = std::abs(r - selectedOrigin->first);
        int dc = std::abs(c - selectedOrigin->second);
        return (dr + dc == 1) && (board->get_cell(r, c) == ' ');
    }

    // Numerical / Word: highlight empty cells once a digit or letter is picked
    if ((currentGame == GameId::Numerical || currentGame == GameId::Word) && selectedCustomSymbol != '\0') {
        return board->get_cell(r, c) == ' ';
    }

    return false;
}

void MainWindow::rebuildBoardGrid() {
    QLayoutItem* item = nullptr;
    while ((item = boardGrid->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }
    cellButtons.clear();

    int rows = board->get_rows();
    int cols = board->get_columns();
    cellButtons.resize(rows, std::vector<QPushButton*>(cols, nullptr));

    int btnSize = (rows >= 6 || cols >= 7) ? 56 : 76;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            auto* btn = new QPushButton("", boardContainer);
            btn->setFixedSize(btnSize, btnSize);
            btn->setFont(QFont("Segoe UI", 20, QFont::Bold));
            btn->setCursor(Qt::PointingHandCursor);
            btn->setProperty("row", r);
            btn->setProperty("col", c);
            btn->installEventFilter(this);

            if (!isPlayableCell(r, c)) {
                btn->setVisible(false);
            } else {
                connect(btn, &QPushButton::clicked, this, [this, r, c]() {
                    onCellClicked(r, c);
                });
            }

            boardGrid->addWidget(btn, r, c);
            cellButtons[r][c] = btn;
        }
    }
}

void MainWindow::rebuildSymbolTray() {
    QLayoutItem* item = nullptr;
    while ((item = trayLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }

    if (currentGame != GameId::Numerical && currentGame != GameId::Word) {
        trayContainer->setVisible(false);
        return;
    }

    trayContainer->setVisible(true);
    selectedCustomSymbol = '\0';

    if (currentGame == GameId::Numerical) {
        const std::string digits = (currentTurnIndex == 0) ? "13579" : "2468";
        const auto& mat = board->get_board_matrix();

        for (char d : digits) {
            bool alreadyUsed = false;
            for (const auto& row : mat) {
                for (char cell : row) {
                    if (cell == d) alreadyUsed = true;
                }
            }

            auto* btn = new QPushButton(QString(d), trayContainer);
            btn->setFixedSize(42, 42);
            btn->setEnabled(!alreadyUsed);
            btn->setCursor(Qt::PointingHandCursor);
            btn->setStyleSheet(
                "QPushButton { background-color: #162033; border: 1px solid #38bdf8; border-radius: 8px; font-weight: bold; font-size: 16px; color: #38bdf8; }"
                "QPushButton:hover { background-color: #0284c7; color: #ffffff; }"
                "QPushButton:disabled { background-color: #0b1120; border-color: #1e293b; color: #475569; }"
                );
            connect(btn, &QPushButton::clicked, this, [this, d]() {
                onSymbolButtonClicked(d);
            });
            trayLayout->addWidget(btn);
        }
    } else if (currentGame == GameId::Word) {
        for (char ch = 'A'; ch <= 'Z'; ++ch) {
            auto* btn = new QPushButton(QString(ch), trayContainer);
            btn->setFixedSize(25, 34);
            btn->setCursor(Qt::PointingHandCursor);
            btn->setStyleSheet(
                "QPushButton { background-color: #162033; border: 1px solid #334155; border-radius: 6px; font-weight: bold; font-size: 11px; color: #e2e8f0; }"
                "QPushButton:hover { background-color: #0284c7; border-color: #38bdf8; color: #ffffff; }"
                );
            connect(btn, &QPushButton::clicked, this, [this, ch]() {
                onSymbolButtonClicked(ch);
            });
            trayLayout->addWidget(btn);
        }
    }
}

// ==========================================
// USER CLICKS & TURN EXECUTION
// ==========================================
void MainWindow::onSymbolButtonClicked(char sym) {
    selectedCustomSymbol = sym;
    refreshBoardUI();
    statusLabel->setText(QString::fromStdString(engine->get_current_player().get_name())
                         + " selected '" + QString(sym) + "' — click a highlighted square");
}

void MainWindow::onCellClicked(int r, int c) {
    if (!engine || engine->get_status() != bgf::GameStatus::IN_PROGRESS) return;

    const auto& active = engine->get_current_player();
    if (active.get_type() != bgf::PlayerType::HUMAN) return;

    std::string moverName = active.get_name();
    char placedSym = active.get_symbol();
    int targetR = r;
    int targetC = c;
    bool moved = false;

    if (currentGame == GameId::FourInARow) {
        // Find landing row for the move log before submitting
        for (int row = 5; row >= 0; --row) {
            if (board->get_cell(row, c) == ' ') {
                targetR = row;
                break;
            }
        }
        moved = engine->submit_move(bgf::Move<char>(0, c, placedSym));
    }
    else if (currentGame == GameId::FourByFour) {
        char cellVal = board->get_cell(r, c);
        if (cellVal == placedSym) {
            selectedOrigin = std::make_pair(r, c);
            refreshBoardUI();
            statusLabel->setText("Piece selected — click a green highlighted square");
            return;
        }
        if (selectedOrigin.has_value()) {
            moved = engine->submit_move(bgf::Move<char>(
                r, c, placedSym, selectedOrigin->first, selectedOrigin->second));
            if (moved) selectedOrigin.reset();
        }
    }
    else if (currentGame == GameId::Numerical || currentGame == GameId::Word) {
        if (selectedCustomSymbol == '\0') {
            statusLabel->setText("Select a number/letter from the bottom tray first!");
            return;
        }
        placedSym = selectedCustomSymbol;
        moved = engine->submit_move(bgf::Move<char>(r, c, placedSym));
        if (moved) selectedCustomSymbol = '\0';
    }
    else {
        moved = engine->submit_move(bgf::Move<char>(r, c, placedSym));
    }

    if (!moved) {
        statusLabel->setText("Invalid move — choose a valid square!");
        return;
    }

    currentTurnIndex = 1 - currentTurnIndex;
    checkPostMoveState(targetR, targetC, placedSym, moverName);
}

void MainWindow::onAiTurnTimeout() {
    if (!engine || engine->get_status() != bgf::GameStatus::IN_PROGRESS) return;

    std::string aiName = engine->get_current_player().get_name();
    auto beforeMat = board->get_board_matrix();

    if (engine->step_ai()) {
        auto afterMat = board->get_board_matrix();
        int changedR = -1, changedC = -1;
        char changedSym = '?';

        for (int r = 0; r < board->get_rows(); ++r) {
            for (int c = 0; c < board->get_columns(); ++c) {
                if (beforeMat[r][c] != afterMat[r][c] && afterMat[r][c] != ' ') {
                    changedR = r;
                    changedC = c;
                    changedSym = afterMat[r][c];
                }
            }
        }

        currentTurnIndex = 1 - currentTurnIndex;
        checkPostMoveState(changedR, changedC, changedSym, aiName);
    }
}

void MainWindow::checkPostMoveState(int lastR, int lastC, char lastSym, const std::string& moverName) {
    if (lastR >= 0 && lastC >= 0) {
        lastMoveCell = std::make_pair(lastR, lastC);
        QString shownSym = (currentGame == GameId::MemoryXO) ? "?" : QString(lastSym);
        moveLogList->addItem(QString("#%1  %2 → (%3, %4)  [%5]")
                                 .arg(moveLogList->count() + 1)
                                 .arg(QString::fromStdString(moverName))
                                 .arg(lastR)
                                 .arg(lastC)
                                 .arg(shownSym));
        moveLogList->scrollToBottom();
    }

    rebuildSymbolTray();
    refreshBoardUI();

    if (engine->get_status() == bgf::GameStatus::IN_PROGRESS) {
        if (engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
            QTimer::singleShot(350, this, &MainWindow::onAiTurnTimeout);
        }
    } else {
        matchClockTimer->stop();

        QString msg = QString::fromStdString(engine->get_status_message());
        bool isDraw = (engine->get_status() == bgf::GameStatus::DRAW);

        if (isDraw) {
            ++draws;
        } else {
            // Player who just moved won (or lost in Misere)
            int winnerIdx = (engine->get_status() == bgf::GameStatus::WIN)
                                ? (1 - currentTurnIndex)
                                : currentTurnIndex;
            if (winnerIdx == 0) ++p1Wins;
            else ++p2Wins;
        }

        sessionScoreLabel->setText(QString("Series — P1: %1  •  Draws: %2  •  P2: %3")
                                       .arg(p1Wins).arg(draws).arg(p2Wins));

        resultTitleLabel->setText(isDraw ? "It's a Draw!" : msg);
        resultSubLabel->setText(isDraw
                                    ? "Board complete with no winner."
                                    : "Finished in " + clockLabel->text() + " • Click 'Play Again' for a rematch.");

        resultBanner->setStyleSheet(isDraw
                                        ? "QFrame { background-color: #162033; border: 2px solid #94a3b8; border-radius: 14px; padding: 8px; } QLabel { background: transparent; border: none; }"
                                        : "QFrame { background-color: #162033; border: 2px solid #fbbf24; border-radius: 14px; padding: 8px; } QLabel { background: transparent; border: none; }"
                                    );
        resultBanner->setVisible(true);
    }
}

void MainWindow::refreshBoardUI() {
    const auto displayMat = board->get_display_matrix();
    const auto actualMat  = board->get_board_matrix();
    int rows = board->get_rows();
    int cols = board->get_columns();
    bool gameOver = (engine->get_status() != bgf::GameStatus::IN_PROGRESS);

    // For Four-in-a-Row column hover preview, find lowest empty row in hoveredCol
    int previewDropRow = -1;
    if (currentGame == GameId::FourInARow && hoveredCol >= 0 && !gameOver) {
        for (int r = rows - 1; r >= 0; --r) {
            if (actualMat[r][hoveredCol] == ' ') {
                previewDropRow = r;
                break;
            }
        }
    }

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (!isPlayableCell(r, c)) continue;

            char val = displayMat[r][c];

            if (currentGame == GameId::MemoryXO) {
                if (gameOver) {
                    val = actualMat[r][c];
                } else if (actualMat[r][c] != ' ') {
                    val = '?';
                }
            }

            QPushButton* btn = cellButtons[r][c];
            btn->setText(val == ' ' ? "" : QString(val));

            bool isSelected = selectedOrigin.has_value()
                              && selectedOrigin->first == r
                              && selectedOrigin->second == c;
            bool isLastMove = lastMoveCell.has_value()
                              && lastMoveCell->first == r
                              && lastMoveCell->second == c;
            bool isHint     = isValidTargetHint(r, c);
            bool isDropSpot = (currentGame == GameId::FourInARow && r == previewDropRow && c == hoveredCol);
            bool isColHover = (currentGame == GameId::FourInARow && c == hoveredCol && val == ' ');

            QString borderStyle = isLastMove
                                      ? "border: 2px solid #38bdf8;"
                                      : "border: 1px solid #26354d;";

            if (isSelected) {
                btn->setStyleSheet("background-color: #422006; border: 2px solid #fbbf24; border-radius: 12px; color: #fbbf24;");
            } else if (isHint || isDropSpot) {
                btn->setStyleSheet("background-color: #064e3b; border: 2px dashed #34d399; border-radius: 12px; color: #6ee7b7;");
            } else if (val == '?') {
                btn->setStyleSheet("background-color: #2e1065; border: 1px solid #8b5cf6; border-radius: 12px; color: #c4b5fd;");
            } else if (val == 'X' || val == 'S') {
                btn->setStyleSheet("background-color: #162033; " + borderStyle + " border-radius: 12px; color: #38bdf8;");
            } else if (val == 'O' || val == 'U') {
                btn->setStyleSheet("background-color: #162033; " + borderStyle + " border-radius: 12px; color: #fb7185;");
            } else if (val != ' ') {
                btn->setStyleSheet("background-color: #162033; " + borderStyle + " border-radius: 12px; color: #34d399;");
            } else if (isColHover) {
                btn->setStyleSheet("background-color: #1e2d47; border: 1px solid #38bdf8; border-radius: 12px;");
            } else {
                btn->setStyleSheet(
                    "QPushButton { background-color: #162033; border: 1px solid #26354d; border-radius: 12px; }"
                    "QPushButton:hover { background-color: #1e2d47; border-color: #475569; }"
                    );
            }
        }
    }

    // Live SUS scoreboard
    if (currentGame == GameId::SUS) {
        auto* sus = dynamic_cast<SUSBoard*>(board.get());
        if (sus) {
            extraScoreLabel->setVisible(true);
            extraScoreLabel->setText(QString("Score  —  S: %1   |   U: %2")
                                         .arg(sus->getSplayer())
                                         .arg(sus->getUplayer()));
        }
    } else {
        extraScoreLabel->setVisible(false);
    }

    if (!gameOver) {
        const auto& p = engine->get_current_player();
        statusLabel->setText(QString("Turn: %1 (%2)")
                                 .arg(QString::fromStdString(p.get_name()))
                                 .arg(p.get_symbol()));
    } else {
        statusLabel->setText("Match Finished");
    }
}

void MainWindow::onBackToMenuClicked() {
    matchClockTimer->stop();
    engine.reset();
    board.reset();
    resultBanner->setVisible(false);
    switchPageWithFade(menuPage);
}
