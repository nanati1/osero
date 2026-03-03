#include "Stage.h"


#define CELL 64
#define ORG_X 100
#define ORG_Y 50

Stage::Stage() {}

void Stage::Update() {
    int mx, my;
    GetMousePoint(&mx, &my);

    if (GetMouseInput() & MOUSE_INPUT_LEFT) {
        int x = (mx - ORG_X) / CELL;
        int y = (my - ORG_Y) / CELL;

        if (board.IsPuttable(x, y)) {
            board.Put(x, y);
        }
    }

    // ゲーム終了
    if (!gameEnd && board.IsGameEnd()) {
        int black = board.CountStone(BLACK);
        int white = board.CountStone(WHITE);

        if (black > white)
            result = "BLACK WIN";
        else if (white > black)
            result = "WHITE WIN";
        else
            result = "DRAW";

        gameEnd = true;
        return; // ★ これ超重要
    }

    // パス判定
    if (!board.HasAnyPuttable()) {
        board.Pass();
    }
}

void Stage::Draw() {
    // 盤
    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            DrawBox(
                ORG_X + x * CELL,
                ORG_Y + y * CELL,
                ORG_X + (x + 1) * CELL,
                ORG_Y + (y + 1) * CELL,
                GetColor(0, 128, 0),
                TRUE
            );

            // 枠
            DrawBox(
                ORG_X + x * CELL,
                ORG_Y + y * CELL,
                ORG_X + (x + 1) * CELL,
                ORG_Y + (y + 1) * CELL,
                GetColor(0, 0, 0),
                FALSE
            );

            // 石
            Stone s = board.Get(x, y);
            if (s != EMPTY) {
                DrawCircle(
                    ORG_X + x * CELL + CELL / 2,
                    ORG_Y + y * CELL + CELL / 2,
                    CELL / 2 - 4,
                    s == BLACK ? GetColor(0, 0, 0) : GetColor(255, 255, 255),
                    TRUE
                );
            }

            // ★ ハイライト
            if (board.IsPuttable(x, y)) {
                SetDrawBlendMode(DX_BLENDMODE_ALPHA, 80);

                int hlColor =
                    (board.GetTurn() == BLACK)
                    ? GetColor(0, 0, 0)     // 黒番：黒
                    : GetColor(255, 255, 255); // 白番：白

                DrawCircle(
                    ORG_X + x * CELL + CELL / 2,
                    ORG_Y + y * CELL + CELL / 2,
                    CELL / 4,
                    hlColor,
                    TRUE
                );

                SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
            }
        }
    }
	// ターン表示
    if (!gameEnd) {
        Stone turn = board.GetTurn();

        const char* text =
            (turn == BLACK) ? "BLACK TURN" : "WHITE TURN";

        int textColor =
            (turn == BLACK)
            ? GetColor(0, 0, 0)
            : GetColor(255, 255, 255);

        // 背景
        DrawBox(10, 10, 210, 40, GetColor(0, 150, 0), TRUE);
        DrawString(20, 15, text, textColor);
    }

	// 結果表示
    if (gameEnd) {
        DrawBox(150, 200, 450, 300, GetColor(0, 0, 0), TRUE);
        DrawString(200, 230, result.c_str(), GetColor(255, 255, 255));
    }
}