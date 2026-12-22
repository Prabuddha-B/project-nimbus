#include "../Game.h"
#include <cassert>
#include <cmath>
#include <cstdlib>
#include <cstdio>

struct State {
    float x, z, angle, speed, sx, sz, heading;
};

static State simulate(int fps) {
    std::srand(42);
    resetGame();
    gameState = 1;
    keyUp = keyLeft = true;
    int previous = 0;
    for (int frame = 1; frame <= fps * 3; ++frame) {
        const int now = frame * 1000 / fps;
        advanceGame(now - previous);
        previous = now;
        assert(isInsidePitch(playerX, playerZ));
        assert(isInsidePitch(snitchX, snitchZ));
    }
    assert(playerAngle == 450.0f); // 180 ticks at 2.5 degrees per tick
    return {playerX, playerZ, playerAngle, currentSpeed, snitchX, snitchZ, currentSnitchAngle};
}

static void compare(const State& a, const State& b) {
    assert(a.x == b.x && a.z == b.z && a.angle == b.angle && a.speed == b.speed);
    assert(a.sx == b.sx && a.sz == b.sz && a.heading == b.heading);
}

int main() {
    const State expected = simulate(60);
    compare(expected, simulate(30));
    compare(expected, simulate(144));

    resetGame();
    advanceGame(1000);
    assert(playerZ == 40 && snitchZ == -40 && currentSnitchAngle == 0);
    assert(!keyLeft && !keyUp && currentSpeed == 0 && cameraMode == 1);
    gameState = 1;
    snitchX = snitchZ = 0; // Exactly on the initial waypoint.
    advanceGame(16);
    assert(snitchX == 0 && snitchZ == 0);
    advanceGame(1);
    assert(std::isfinite(snitchX) && std::isfinite(snitchZ));
    assert(snitchX != 0 || snitchZ != 0);

    resetGame();
    gameState = 1;
    keyLeft = true;
    advanceGame(5000);
    assert(playerAngle == 37.5f); // At most 15 catch-up steps.
    resetGame();
    gameState = 1;
    snitchZ = playerZ - 2.5f;
    updatePlayerMovement();
    assert(gameState == 1);
    snitchZ = playerZ - 2.49f;
    advanceGame(17);
    assert(gameState == 2);
    const float caught = snitchZ;
    advanceGame(100);
    assert(snitchZ == caught);
    std::puts("Gameplay checks passed");
}
