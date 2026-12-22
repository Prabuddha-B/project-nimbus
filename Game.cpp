#include "Game.h"
#include <cmath>
#include <cstdlib>

int gameState = 0;
int cameraMode = 1;

// Spawn player at the bottom of the pitch
float playerX = 0.0f;
float playerZ = 40.0f;
float playerAngle = 0.0f;

// Spawn the snitch on the other side of the pitch
float snitchX = 0.0f;
float snitchZ = -40.0f;
float currentSnitchAngle = 0.0f;

static float waypointX = 0.0f;
static float waypointZ = 0.0f;
static unsigned int tick = 0;
static unsigned int tickRemainder = 0;

// Smooth Physical Variables for Player Movement
bool keyUp = false;
bool keyDown = false;
bool keyLeft = false;
bool keyRight = false;
float currentSpeed = 0.0f;


// Camera Variables
bool isInsidePitch(float targetX, float targetZ) {

    float a = 28.0f;
    float b = 58.0f;

    // The Ellipse Equation
    float value = (targetX * targetX) / (a * a) + (targetZ * targetZ) / (b * b);

    // If the value is less than or equal to 1, the coordinate is safely inside the grass
    return (value <= 1.0f);
}


// Update Player Movement based on Keyboard Input
void updatePlayerMovement() {
    if (gameState != 1) return;

    if (keyLeft) playerAngle += 2.5f;
    if (keyRight) playerAngle -= 2.5f;

    // Acceleration
    if (keyUp) {
        currentSpeed += 0.02f;
    }
    else if (keyDown) {
        currentSpeed -= 0.02f;
    }

    //  More Gliding (Friction)
    currentSpeed *= 0.95f;

    //  reduced max speeds 
    if (currentSpeed > 0.6f) currentSpeed = 0.6f;
    if (currentSpeed < -0.3f) currentSpeed = -0.3f;

    //  Calculate next position
    float rad = playerAngle * 3.14159f / 180.0f;
    float nextX = playerX - currentSpeed * sin(rad);
    float nextZ = playerZ - currentSpeed * cos(rad);

    // Boundary Collision
    if (isInsidePitch(nextX, nextZ)) {
        playerX = nextX;
        playerZ = nextZ;
    }
    else {
        currentSpeed = 0.0f;
    }

    // Snitch Collision Detection 
    float dx = playerX - snitchX;
    float dz = playerZ - snitchZ;

    // Calculate the straight-line distance between player and snitch
    float distance = sqrt(dx * dx + dz * dz);

    // If the player gets within 2.5 units of the Snitch, they catch it!
    if (distance < 2.5f) {
        gameState = 2;  // Trigger the Victory State
    }
}


// Update the Snitch's AI behavior
static void updateSnitchAI(float time) {
    if (gameState != 1) return;

    float dx = waypointX - snitchX;
    float dz = waypointZ - snitchZ;
    float distToTarget = std::sqrt(dx * dx + dz * dz);

    if (distToTarget < 5.0f || (std::rand() % 1000) < 3) {
        // Normalize against the NEW waypoint, even when we hit the old one exactly.
        do {
            waypointX = (std::rand() % 600) / 10.0f - 30.0f;
            waypointZ = (std::rand() % 1200) / 10.0f - 60.0f;
            dx = waypointX - snitchX;
            dz = waypointZ - snitchZ;
            distToTarget = std::sqrt(dx * dx + dz * dz);
        } while (distToTarget < 5.0f || !isInsidePitch(waypointX, waypointZ));
    }

    //  Normalized forward direction
    float dirX = dx / distToTarget;
    float dirZ = dz / distToTarget;

    //  Perpendicular direction for weaving
    float perpX = -dirZ;
    float perpZ = dirX;

    //  BALANCED Player Evasion
    float evadeX = 0.0f;
    float evadeZ = 0.0f;

    float pdx = snitchX - playerX;
    float pdz = snitchZ - playerZ;
    float distToPlayer = std::sqrt(pdx * pdx + pdz * pdz);

    // Only evade if player is within 15 units (was 25)
    if (distToPlayer < 15.0f && distToPlayer > 0.1f) {
        float evadeStrength = (15.0f - distToPlayer) / 15.0f;

        // Pushes away gently (0.6f) instead of aggressively (1.5f)
        evadeX = (pdx / distToPlayer) * evadeStrength * 0.6f;
        evadeZ = (pdz / distToPlayer) * evadeStrength * 0.6f;
    }

    // BALANCED Speed & Weaving
    float speed = 0.25f + (std::sin(time * 5.0f) * 0.1f) + (std::cos(time * 3.1f) * 0.05f);

    // softer weaving
    float weave = std::sin(time * 8.0f) * 0.15f + std::cos(time * 4.3f) * 0.08f;

    // Combine Target Seeking + Weaving + Player Evasion
    float moveX = (dirX * speed) + (perpX * weave) + evadeX;
    float moveZ = (dirZ * speed) + (perpZ * weave) + evadeZ;

    // Boundary Protection
    float nextX = snitchX + moveX;
    float nextZ = snitchZ + moveZ;

    if (isInsidePitch(nextX, nextZ)) {
        snitchX = nextX;
        snitchZ = nextZ;
        if (std::abs(moveX) > 0.0001f || std::abs(moveZ) > 0.0001f) {
            currentSnitchAngle = std::atan2(moveX, moveZ) * 180.0f / 3.14159f;
        }
    }
    else {
        // Reselect a valid waypoint on the next simulation tick.
        waypointX = snitchX;
        waypointZ = snitchZ;
    }
}

// Accumulate integer fractions of a tick so 30, 60 and 144 Hz give the same result.
void advanceGame(unsigned int elapsedMs) {
    if (gameState != 1) return;
    // Avoid a burst of movement after a long pause or a debugger stop.
    if (elapsedMs > 250u) elapsedMs = 250u;
    tickRemainder += elapsedMs * 60u;
    while (tickRemainder >= 1000u && gameState == 1) {
        tickRemainder -= 1000u;
        ++tick;
        updatePlayerMovement();
        updateSnitchAI(tick / 60.0f);
    }
}

// Reset all game variables for a new round.
void resetGame() {
    
    gameState = 0;
    tick = tickRemainder = 0;
    waypointX = waypointZ = currentSnitchAngle = 0.0f;

    //  Reset Player Position and Angle
    playerX = 0.0f;
    playerZ = 40.0f;
    playerAngle = 0.0f;

    //  Kill all physics momentum and clear keyboard flags
    currentSpeed = 0.0f;
    keyUp = false;
    keyDown = false;
    keyLeft = false;
    keyRight = false;

    // Reset Snitch Position to the opposite side of the pitch
    snitchX = 0.0f;
    snitchZ = -40.0f;

    // Reset Camera back to Free Roam (Optional, but good for a fresh start)
    cameraMode = 1;
}
