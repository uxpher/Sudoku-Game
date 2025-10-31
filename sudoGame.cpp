#include "sudoGame.h"
#include "showWindows.h"
bool SudokuGame::isValidPlacement(int row, int col, int num) {
    return board[row][col] == 0 &&
        isValidInRow(row, num) &&
        isValidInCol(col, num) &&
        isValidInBox(row - row % 3, col - col % 3, num);
}

bool SudokuGame::solveSudoku() {
    int row, col;

    // 如果没有空位置，数独已解决
    if (!findEmptyLocation(row, col)) return true;

    // 尝试数字1-9
    for (int num = 1; num <= 9; num++) {
        if (isValidPlacement(row, col, num)) {
            // 尝试放置数字
            board[row][col] = num;

            // 递归解决剩下的部分
            if (solveSudoku()) return true;

            // 如果失败，回溯
            board[row][col] = 0;
        }
    }
    return false;
}

void SudokuGame::generateSolution() {
    // 清空棋盘
    memset(board, 0, sizeof(board));

    // 填充对角线上的3个3x3宫格
    fillDiagonalBoxes();

    // 解决剩余部分
    solveSudoku();

    // 保存解决方案
    memcpy(solution, board, sizeof(board));
}

void SudokuGame::fillDiagonalBoxes() {
    for (int i = 0; i < 9; i += 3) {
        fillBox(i, i);
    }
}

void SudokuGame::fillBox(int row, int col) {
    int num;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            do {
                num = rand() % 9 + 1;
            } while (!isValidInBox(row, col, num));

            board[row + i][col + j] = num;
        }
    }
}

void SudokuGame::createPuzzle(int difficulty) {
    // 复制解决方案到初始棋盘
    memcpy(initial, solution, sizeof(solution));
    memcpy(board, solution, sizeof(solution));

    // 根据难度确定要移除的数字数量
    int cellsToRemove;
    switch (difficulty) {
    case 1: cellsToRemove = 40; break; // 简单
    case 2: cellsToRemove = 50; break; // 中等
    case 3: cellsToRemove = 60; break; // 困难
    default: cellsToRemove = 50;
    }

    // 随机移除数字
    int removed = 0;
    while (removed < cellsToRemove) {
        int row = rand() % 9;
        int col = rand() % 9;

        if (initial[row][col] != 0) {
            initial[row][col] = 0;
            board[row][col] = 0;
            removed++;
        }
    }

    // 标记固定格子
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            fixed[i][j] = (initial[i][j] != 0);
        }
    }
}

bool SudokuGame::checkGameComplete() {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board[i][j] != solution[i][j]) {
                return false;
            }
        }
    }
    return true;
}

bool SudokuGame::isKeyPressed(int virtualKey) {
    return (GetAsyncKeyState(virtualKey) & 0x8000) != 0;
}

SudokuGame::SudokuGame() {
    // 初始化图形窗口
    initgraph(800, 600);
    SetWindowText(GetHWnd(), "数独游戏");

    // 创建缓冲图像
    buffer = new IMAGE(800, 600);

    selectedX = selectedY = 0;
    mistakes = 0;
    gameOver = false;

    // 设置随机数种子
    srand(static_cast<unsigned int>(time(NULL)));

    generateNewGame(2);
}

void SudokuGame::drawBoard() {
    // 开始在缓冲图像上绘制
    SetWorkingImage(buffer);

    // 清空缓冲图像
    setbkcolor(RGB(240, 240, 240));  // 浅灰
    cleardevice();

    // 标题
    settextcolor(BLUE);
    settextstyle(36, 0, _T("宋体"));
    outtextxy(300, 20, _T("数独游戏"));

    // 错误计数
    settextstyle(20, 0, _T("宋体"));
    char mistakesText[50];
    sprintf_s(mistakesText, "错误: %d/%d", mistakes, MAX_MISTAKES - 1);
    outtextxy(600, 30, mistakesText);

    // 操作说明
    settextcolor(BLACK);
    settextstyle(14, 0, _T("宋体"));
    outtextxy(50, 500, _T("操作说明: 点击选择格子, 按1-9输入数字, 按0清除, 按R重新开始"));

    // 棋盘背景
    setfillcolor(WHITE);
    fillrectangle(50, 100, 500, 550);

    // 格子和数字
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            int x = 50 + j * 50;
            int y = 100 + i * 50;

            // 格子背景
            if (i == selectedY && j == selectedX) {
                setfillcolor(RGB(200, 230, 255)); // 选中时 浅蓝色
            }
            else if (fixed[i][j]) {
                setfillcolor(RGB(240, 240, 240)); // 固定格子 浅灰色
            }
            else {
                setfillcolor(WHITE);
            }
            fillrectangle(x, y, x + 50, y + 50);

            // 格子边框
            setlinecolor(BLACK);
            rectangle(x, y, x + 50, y + 50);

            // 数字
            if (board[i][j] != 0) {
                if (fixed[i][j]) {
                    settextcolor(BLACK); // 固定数字 黑色
                }
                else {
                    if (board[i][j] == solution[i][j]) {
                        settextcolor(BLUE); // 正确（玩家输入数字） 蓝色
                    }
                    else {
                        settextcolor(RED);  // 错误（玩家输入数字） 红色
                    }
                }

                settextstyle(24, 0, _T("宋体"));
                char numStr[2];
                sprintf_s(numStr, "%d", board[i][j]);

                // 居中显示数字
                int textWidth = textwidth(numStr);
                int textHeight = textheight(numStr);
                int textX = x + (50 - textWidth) / 2;
                int textY = y + (50 - textHeight) / 2;

                outtextxy(textX, textY, numStr);
            }
        }
    }

    // 绘制粗线 分隔3x3宫格
    setlinestyle(PS_SOLID, 3);
    for (int i = 0; i <= 3; i++) {
        line(50 + i * 150, 100, 50 + i * 150, 550);
        line(50, 100 + i * 150, 500, 100 + i * 150);
    }
    setlinestyle(PS_SOLID, 1);

    // 游戏结束 显示
    if (gameOver) {
        if (mistakes >= MAX_MISTAKES) {
            isWin = false;
        }
        else {
            isWin = true;
        }
    }

    // 切换回屏幕并一次性显示
    SetWorkingImage(NULL);
    putimage(0, 0, buffer);
}

void SudokuGame::generateNewGame(int difficulty) {
    generateSolution();
    createPuzzle(difficulty);
    selectedX = selectedY = 0;
    mistakes = 0;
    gameOver = false;
    isWin = false;
}

void SudokuGame::handleKey(int key) {
    if (gameOver) return;

    // 有选中的格子且不是固定格子
    if (!fixed[selectedY][selectedX]) {
        if (key >= '1' && key <= '9') {
            int num = key - '0';
            board[selectedY][selectedX] = num;

            // 检查输入是否正确
            if (num != solution[selectedY][selectedX]) {
                mistakes++;
                if (mistakes >= MAX_MISTAKES) {
                    gameOver = true;
                }
            }
            else {
                // 如果正确，检查游戏是否完成
                if (checkGameComplete()) {
                    gameOver = true;
                }
            }
        }
        else if (key == '0' || key == VK_DELETE) {
            board[selectedY][selectedX] = 0;
        }
    }

    // 处理功能键
    switch (key) {
    case 'r':
    case 'R':
        generateNewGame(2); // 重新开始游戏
        break;
    case 's':
    case 'S':
        // 显示答案
        memcpy(board, solution, sizeof(solution));
        gameOver = true;
        break;
    case VK_UP:
        if (selectedY > 0) selectedY--;
        break;
    case VK_DOWN:
        if (selectedY < 8) selectedY++;
        break;
    case VK_LEFT:
        if (selectedX > 0) selectedX--;
        break;
    case VK_RIGHT:
        if (selectedX < 8) selectedX++;
        break;
    }
}

void SudokuGame::run() {
    while (true) {
        drawBoard();
        if (gameOver) {
            bool restart = showGameOverDialog(isWin);
            if (restart)
                generateNewGame(2);
            else
                break;
        }
        // 检查数字键
        for (int key = '1'; key <= '9'; key++) {
            if (isKeyPressed(key)) {
                handleKey(key);
                // 等待按键释放
                while (isKeyPressed(key)) {
                    Sleep(5);
                }
                break;
            }
        }

        // 检查功能键
        if (isKeyPressed('R')) handleKey('r');
        if (isKeyPressed('S')) handleKey('s');
        if (isKeyPressed(VK_ESCAPE)) break;
        if (isKeyPressed('0')) handleKey('0');

        // 检查方向键
        if (isKeyPressed(VK_UP)) handleKey(VK_UP);
        if (isKeyPressed(VK_DOWN)) handleKey(VK_DOWN);
        if (isKeyPressed(VK_LEFT)) handleKey(VK_LEFT);
        if (isKeyPressed(VK_RIGHT)) handleKey(VK_RIGHT);

        // 处理鼠标输入
        if (MouseHit()) {
            MOUSEMSG msg = GetMouseMsg();
            if (msg.uMsg == WM_LBUTTONDOWN) {
                handleClick(msg.x, msg.y);
            }
        }
        Sleep(5);
    }
}