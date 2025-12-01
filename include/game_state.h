#ifndef GAME_STATE_H
#define GAME_STATE_H

// Game state enumeration
enum class GameState {
    MENU,
    PLAYING,
    PAUSED,
    GAME_OVER
};

// Game manager class
class GameManager {
public:
    GameState current_state;
    int score;
    int health;
    int max_health;
    float game_time;

    // Ammo system
    int laser_ammo;
    int max_laser_ammo;
    int missile_ammo;
    int max_missile_ammo;

    // Win/Lose tracking
    int asteroids_destroyed;
    int asteroids_required;
    float countdown_timer;
    float max_countdown_time;
    bool game_won;

    GameManager();
    void StartGame();
    void PauseGame();
    void ResumeGame();
    void GameOver();
    void GameWon();
    void ReturnToMenu();
    void AddScore(int points);
    void TakeDamage(int damage);
    bool IsPlaying() const;

    // Ammo methods
    bool UseLaserAmmo();
    bool UseMissileAmmo();
    void IncrementAsteroidsDestroyed();

    // Timer and condition checks
    void UpdateTimer(float delta_time);
    bool CheckWinCondition();
    bool CheckLoseCondition();
};

#endif // GAME_STATE_H
