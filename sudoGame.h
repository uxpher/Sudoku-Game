#pragma once
#include <graphics.h>
#include <conio.h>
#include <vector>
#include <algorithm>
#include <ctime>
#include <cstring>
#include "texture.h"

using namespace std;
class SudokuGame 
{
private:
    int board[9][9];          // 当前游戏面板
    int solution[9][9];       // 完整解决方案
    int initial[9][9];        // 初始游戏状态
    bool fixed[9][9];         // 标记哪些格子是固定的（初始数字）
    int selectedX, selectedY; // 当前选中的格子坐标
	bool gameOver;            // 游戏是否结束
	bool isWin;               // 是否成功
    int mistakes;             // 已错误的次数
    const int MAX_MISTAKES = 5; // 最大允许错误次数
    const int MAX_HINTS = 3;
    IMAGE* buffer;            // 双缓冲图像指针
	Texture tex;            // 贴图工具
    bool hintUsed[9][9]; //已标记
    int hintCount;  //初始化提示次数
    bool hKeyPressed = false;
    // 初始化提示文字显示状态
    bool showHintEmptyText = false;  // 默认不显示
    int hintEmptyTextTime = 0;      // 初始时间为0
    // 游戏状态和难度选择
    enum GameState { START_MENU, PLAYING, GAME_OVER };
    GameState currentState;
    int menuSelection; // 0=简单, 1=中等, 2=困难, 3=退出
    int currentDifficulty; // 当前难度

    // 检查数字在行中是否有效
    bool isValidInRow(int row, int num) 
    {
        for (int col = 0; col < 9; col++) 
        {
            if (board[row][col] == num) return false;
        }
        return true;
    }

    // 检查数字在列中是否有效
    bool isValidInCol(int col, int num) 
    {
        for (int row = 0; row < 9; row++) 
        {
            if (board[row][col] == num) return false;
        }
        return true;
    }

    // 检查数字在3x3宫格中是否有效
    bool isValidInBox(int startRow, int startCol, int num) 
    {
        for (int row = 0; row < 3; row++) 
        {
            for (int col = 0; col < 3; col++) 
            {
                if (board[row + startRow][col + startCol] == num) return false;
            }
        }
        return true;
    }

    // 查找空位置
    bool findEmptyLocation(int& row, int& col) 
    {
        for (row = 0; row < 9; row++) 
        {
            for (col = 0; col < 9; col++) 
            {
                if (board[row][col] == 0) return true;
            }
        }
        return false;
    }

    // 检查数字在位置是否有效
    bool isValidPlacement(int row, int col, int num);

    // 解决数独
    bool solveSudoku();

    // 生成完整的数独解决方案
    void generateSolution();

    // 填充对角线上的3x3宫格
    void fillDiagonalBoxes();

    // 填充一个3x3宫格
    void fillBox(int row, int col);

    // 移除数字创建谜题
    void createPuzzle(int difficulty);

    // 检查游戏是否完成
    bool checkGameComplete();

    bool isKeyPressed(int virtualKey);

    // 新增：绘制开始菜单
    void drawStartMenu();

    // 新增：处理开始菜单输入
    void handleMenuInput(int key);

    // 生成一个有效的提示（返回是否成功）
    bool generateHint();
    
public:
    SudokuGame(Texture tex);
    // 析构
    ~SudokuGame() 
    {
        // 清理资源占用
        delete buffer;
        closegraph();
    }

    // 绘制 双缓冲
    void drawBoard();

    // 生成新游戏
    void generateNewGame(int difficulty);

    // 鼠标点击
    void handleClick(int x, int y) 
    {
        if (gameOver || currentState != PLAYING) return;

        // 检查点击是否在棋盘范围内
        if (x >= 50 && x <= 500 && y >= 100 && y <= 550) 
        {
            selectedX = (x - 50) / 50;
            selectedY = (y - 100) / 50;
        }
    }

    // 键盘输入
    void handleKey(int key);

    // 运行游戏
    void run();
};