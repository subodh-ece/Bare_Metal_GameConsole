#include "pong.h"
#include "ssd1306.h"

/* --- Tuning constants (tweak freely after first test) --- */
#define PADDLE_W       3
#define PADDLE_H       14
#define PADDLE_MARGIN  2
#define PADDLE_SPEED   3

#define BALL_SIZE      3
#define BALL_SPEED_X   2
#define BALL_SPEED_Y   1

#define AI_SPEED       1   /* Slower than angled ball_vy (2) so AI is beatable */
#define MAX_SCORE      9   /* Wraps back to 0-0 after 9 */

/* --- Game state --- */
static int16_t player_y;
static int16_t ai_y;
static int16_t ball_x;
static int16_t ball_y;
static int8_t  ball_vx;
static int8_t  ball_vy;
static uint8_t player_score;
static uint8_t ai_score;

/* --- 3x5 bitmap font for digits 0-9 --- */
static const uint8_t font_3x5[10][5] = {
    {0x7, 0x5, 0x5, 0x5, 0x7}, /* 0 */
    {0x2, 0x6, 0x2, 0x2, 0x7}, /* 1 */
    {0x7, 0x1, 0x7, 0x4, 0x7}, /* 2 */
    {0x7, 0x1, 0x7, 0x1, 0x7}, /* 3 */
    {0x5, 0x5, 0x7, 0x1, 0x1}, /* 4 */
    {0x7, 0x4, 0x7, 0x1, 0x7}, /* 5 */
    {0x7, 0x4, 0x7, 0x5, 0x7}, /* 6 */
    {0x7, 0x1, 0x1, 0x1, 0x1}, /* 7 */
    {0x7, 0x5, 0x7, 0x5, 0x7}, /* 8 */
    {0x7, 0x5, 0x7, 0x1, 0x7}  /* 9 */
};

/* --- Private drawing helpers (only rely on SSD1306_DrawPixel) --- */
static void Pong_DrawRect(int16_t x, int16_t y, int16_t w, int16_t h) {
    for (int16_t i = 0; i < w; i++) {
        for (int16_t j = 0; j < h; j++) {
            int16_t px = x + i;
            int16_t py = y + j;
            if (px >= 0 && py >= 0) {
                SSD1306_DrawPixel((uint8_t)px, (uint8_t)py, 1);
            }
        }
    }
}

static void Pong_DrawDigit(int16_t x, int16_t y, uint8_t digit, uint8_t scale) {
    if (digit > 9) {
        return;
    }
    for (uint8_t row = 0; row < 5; row++) {
        uint8_t bits = font_3x5[digit][row];
        for (uint8_t col = 0; col < 3; col++) {
            if (bits & (1U << (2 - col))) {
                Pong_DrawRect(x + (int16_t)(col * scale),
                              y + (int16_t)(row * scale),
                              (int16_t)scale,
                              (int16_t)scale);
            }
        }
    }
}

static void Pong_ResetBall(int8_t dir_x) {
    ball_x  = ((int16_t)SSD1306_WIDTH - BALL_SIZE) / 2;
    ball_y  = ((int16_t)SSD1306_HEIGHT - BALL_SIZE) / 2;
    ball_vx = (dir_x >= 0) ? BALL_SPEED_X : -BALL_SPEED_X;
    ball_vy = ((player_score + ai_score) % 2 == 0) ? BALL_SPEED_Y : -BALL_SPEED_Y;
}

static int8_t Pong_BounceAngle(int16_t paddle_y) {
    int16_t hit_pos = (ball_y + (BALL_SIZE / 2)) - (paddle_y + (PADDLE_H / 2));
    if (hit_pos < -3) {
        return -2;
    } else if (hit_pos > 3) {
        return 2;
    }
    return (ball_vy >= 0) ? 1 : -1;
}

/* --- Public API --- */
void Pong_Init(void) {
    player_score = 0;
    ai_score     = 0;
    player_y     = ((int16_t)SSD1306_HEIGHT - PADDLE_H) / 2;
    ai_y         = player_y;
    Pong_ResetBall(1);
}

void Pong_Update(uint8_t btn_up, uint8_t btn_down) {
    const int16_t screen_w = (int16_t)SSD1306_WIDTH;
    const int16_t screen_h = (int16_t)SSD1306_HEIGHT;
    const int16_t player_x = PADDLE_MARGIN;
    const int16_t ai_x     = screen_w - PADDLE_MARGIN - PADDLE_W;

    /* 1. Player paddle movement */
    if (btn_up && !btn_down) {
        player_y -= PADDLE_SPEED;
    } else if (btn_down && !btn_up) {
        player_y += PADDLE_SPEED;
    }
    if (player_y < 0) {
        player_y = 0;
    } else if (player_y + PADDLE_H > screen_h) {
        player_y = screen_h - PADDLE_H;
    }

    /* 2. Simple AI paddle (chases only when ball moves toward it) */
    if (ball_vx > 0) {
        int16_t ai_center   = ai_y + (PADDLE_H / 2);
        int16_t ball_center = ball_y + (BALL_SIZE / 2);
        if (ball_center < ai_center - 2) {
            ai_y -= AI_SPEED;
        } else if (ball_center > ai_center + 2) {
            ai_y += AI_SPEED;
        }
    }
    if (ai_y < 0) {
        ai_y = 0;
    } else if (ai_y + PADDLE_H > screen_h) {
        ai_y = screen_h - PADDLE_H;
    }

    /* 3. Move ball */
    ball_x += ball_vx;
    ball_y += ball_vy;

    /* 4. Top / bottom wall bounce */
    if (ball_y <= 0) {
        ball_y  = 0;
        ball_vy = (ball_vy < 0) ? -ball_vy : ball_vy;
    } else if (ball_y + BALL_SIZE >= screen_h) {
        ball_y  = screen_h - BALL_SIZE;
        ball_vy = (ball_vy > 0) ? -ball_vy : ball_vy;
    }

    /* 5. Left (player) paddle collision */
    if (ball_vx < 0 &&
        ball_x <= player_x + PADDLE_W &&
        ball_x + BALL_SIZE >= player_x &&
        ball_y + BALL_SIZE > player_y &&
        ball_y < player_y + PADDLE_H) {
        ball_x  = player_x + PADDLE_W;
        ball_vx = BALL_SPEED_X;
        ball_vy = Pong_BounceAngle(player_y);
    }

    /* 6. Right (AI) paddle collision */
    if (ball_vx > 0 &&
        ball_x + BALL_SIZE >= ai_x &&
        ball_x <= ai_x + PADDLE_W &&
        ball_y + BALL_SIZE > ai_y &&
        ball_y < ai_y + PADDLE_H) {
        ball_x  = ai_x - BALL_SIZE;
        ball_vx = -BALL_SPEED_X;
        ball_vy = Pong_BounceAngle(ai_y);
    }

    /* 7. Scoring */
    if (ball_x + BALL_SIZE < 0) {
        ai_score++;
        if (ai_score > MAX_SCORE) {
            player_score = 0;
            ai_score     = 0;
        }
        Pong_ResetBall(1);
    } else if (ball_x >= screen_w) {
        player_score++;
        if (player_score > MAX_SCORE) {
            player_score = 0;
            ai_score     = 0;
        }
        Pong_ResetBall(-1);
    }
}

void Pong_Render(void) {
    const int16_t screen_w = (int16_t)SSD1306_WIDTH;
    const int16_t screen_h = (int16_t)SSD1306_HEIGHT;
    const int16_t player_x = PADDLE_MARGIN;
    const int16_t ai_x     = screen_w - PADDLE_MARGIN - PADDLE_W;

    SSD1306_ClearBuffer();

    /* Dashed center net */
    for (int16_t y = 0; y < screen_h; y += 6) {
        Pong_DrawRect((screen_w / 2) - 1, y, 2, 3);
    }

    /* Scores (scaled 2x -> 6x10 px) */
    Pong_DrawDigit(46, 4, player_score, 2);
    Pong_DrawDigit(76, 4, ai_score, 2);

    /* Paddles and ball */
    Pong_DrawRect(player_x, player_y, PADDLE_W, PADDLE_H);
    Pong_DrawRect(ai_x, ai_y, PADDLE_W, PADDLE_H);
    Pong_DrawRect(ball_x, ball_y, BALL_SIZE, BALL_SIZE);

    SSD1306_UpdateScreen();
}
