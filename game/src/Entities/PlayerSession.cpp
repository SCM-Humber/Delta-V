#include "entities/PlayerSession.h"

void PlayerSession::NewGame() {
    lives = maxLives;
    state = State::Alive;
}

void PlayerSession::Spawn(Vector2 pos) {
    ship.Init(pos);
    state = State::Alive;
}

void PlayerSession::Update() {
    ship.Update();
}

bool PlayerSession::FixedUpdate(float dt, ProjectileManager& proj) {
    ship.FixedUpdate(dt, proj);    // returns early if dead
    if (state != State::Dead) return false;

    respawnTimer.Update(dt);
    if (!respawnTimer.IsFinished()) return false;

    if (lives > 0) return true;    // scene resets the round, then calls Spawn()
    state = State::GameOver;
    return false;
}

void PlayerSession::Kill() {
    if (state != State::Alive) return; // one collision can't take two lives
    deathPos = ship.GetPos();
    ship.Kill();
    --lives;
    state = State::Dead;
    respawnTimer.Stop();
    respawnTimer.Start();
}

void PlayerSession::Draw() {
    ship.Draw();
    if (state == State::Dead) {
        float t = respawnTimer.getProgress();
        //DrawCircleLinesV(deathPos, 20.0f + t * 160.0f, Fade(YELLOW, 1.0f - t));
        DrawCircleV(deathPos, 20.0f + t * 160.0f, Fade(ColorLerp(RED, DARKGRAY, t * 2.0f), 1.0f - t));
        DrawCircleV(deathPos, 20.0f + t * 120.0f, Fade(ColorLerp(ORANGE, GRAY, t * 2.0f), 1.0f - t));
        DrawCircleV(deathPos, 20.0f + t * 80.0f, Fade(ColorLerp(YELLOW, LIGHTGRAY, t * 2.0f), 1.0f - t));
    }
}

void PlayerSession::DrawHUD() {
    for (int i = 0; i < lives; ++i) {
        float x = 3700.0f - i * 70.0f, y = 110.0f;
        DrawTriangle({ x, y - 25 }, { x - 18, y + 18 }, { x + 18, y + 18 }, WHITE);
        DrawTriangle({ x, y - 17 }, { x - 12, y + 12 }, { x + 12, y + 12 }, ColorLerp(WHITE, BLACK, 0.5f));
    }
    if (state == State::GameOver) {
        const char* msg = "GAME OVER";
        const char* sub = "Press any key to restart";
        DrawRectangle(960, 850, 1920, 400, RED);
        DrawRectangle(968, 858, 1904, 384, BLACK);
        DrawText(msg, (3840 - MeasureText(msg, 200)) / 2, 900, 200, RED);
        DrawText(sub, (3840 - MeasureText(sub, 80)) / 2, 1150, 80, LIGHTGRAY);
    }
}