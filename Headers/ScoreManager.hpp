#pragma once

class ScoreManager
{
private:
    unsigned int current;

    std::multimap<unsigned int, std::string, std::greater<unsigned int>> leaderboard;

    const unsigned int MAX_LEADERBOARD_SIZE = 5;

    bool score_saved;
public:
    ScoreManager();

    void reset();

    void update(int);

    void load_leaderboard();

    void save_leaderboard();

    void add_score(unsigned int i_score, const std::string& i_name);

    void set_saved(bool i_saved);

    bool get_saved();

    unsigned int get_current_score();

    const std::multimap<unsigned int, std::string, std::greater<unsigned int>>& get_leaderboard() const; 
};