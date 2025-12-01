#include "game_state.h"
#include <iostream>

GameManager::GameManager() {
    current_state = GameState::MENU;
    score = 0;
    health = 100;
    max_health = 100;
    game_time = 0.0f;

    // Initialize ammo system
    max_laser_ammo = 10;
    laser_ammo = max_laser_ammo;
    max_missile_ammo = 3;
    missile_ammo = max_missile_ammo;

    // Initialize win/lose tracking
    asteroids_destroyed = 0;
    asteroids_required = 10;
    max_countdown_time = 90.0f;  // Changed from 30s to 90s (1 min 30 sec)
    countdown_timer = max_countdown_time;
    game_won = false;
}

void GameManager::StartGame() {
    current_state = GameState::PLAYING;
    score = 0;
    health = max_health;
    game_time = 0.0f;

    // Reset ammo
    laser_ammo = max_laser_ammo;
    missile_ammo = max_missile_ammo;

    // Reset win/lose tracking
    asteroids_destroyed = 0;
    countdown_timer = max_countdown_time;
    game_won = false;

    std::cout << "Game Started! Destroy " << asteroids_required << " asteroids in " << max_countdown_time << " seconds!" << std::endl;
}

void GameManager::PauseGame() {
    if (current_state == GameState::PLAYING) {
        current_state = GameState::PAUSED;
        std::cout << "Game Paused" << std::endl;
    }
}

void GameManager::ResumeGame() {
    if (current_state == GameState::PAUSED) {
        current_state = GameState::PLAYING;
        std::cout << "Game Resumed" << std::endl;
    }
}

void GameManager::GameOver() {
    if (current_state != GameState::GAME_OVER) {
        current_state = GameState::GAME_OVER;
        game_won = false;
        std::cout << "GAME OVER! Final Score: " << score << std::endl;
    }
}

void GameManager::GameWon() {
    if (current_state != GameState::GAME_OVER) {
        current_state = GameState::GAME_OVER;
        game_won = true;
        std::cout << "VICTORY! You destroyed " << asteroids_destroyed << " asteroids! Final Score: " << score << std::endl;
    }
}

void GameManager::ReturnToMenu() {
    current_state = GameState::MENU;
    std::cout << "Returning to main menu" << std::endl;
}

void GameManager::AddScore(int points) {
    score += points;
}

void GameManager::TakeDamage(int damage) {
    health -= damage;
    if (health < 0) health = 0;
    std::cout << "Ship hit! Health: " << health << "/" << max_health << std::endl;

    if (health <= 0) {
        GameOver();
    }
}

bool GameManager::IsPlaying() const {
    return current_state == GameState::PLAYING;
}

// Ammo methods
bool GameManager::UseLaserAmmo() {
    if (laser_ammo > 0) {
        laser_ammo--;
        return true;
    }
    std::cout << "Out of laser ammo!" << std::endl;
    return false;
}

bool GameManager::UseMissileAmmo() {
    if (missile_ammo > 0) {
        missile_ammo--;
        return true;
    }
    std::cout << "Out of missile ammo!" << std::endl;
    return false;
}

void GameManager::IncrementAsteroidsDestroyed() {
    asteroids_destroyed++;
    std::cout << "Asteroids destroyed: " << asteroids_destroyed << "/" << asteroids_required << std::endl;
}

// Timer and condition checks
void GameManager::UpdateTimer(float delta_time) {
    if (current_state == GameState::PLAYING) {
        countdown_timer -= delta_time;
        if (countdown_timer < 0.0f) {
            countdown_timer = 0.0f;
        }
    }
}

bool GameManager::CheckWinCondition() {
    return (asteroids_destroyed >= asteroids_required &&
            countdown_timer > 0.0f);
}

bool GameManager::CheckLoseCondition() {
    // Lose if timer runs out OR health is 0 OR out of both ammo types
    return (countdown_timer <= 0.0f) ||
           (health <= 0) ||
           (laser_ammo <= 0 && missile_ammo <= 0);
}
