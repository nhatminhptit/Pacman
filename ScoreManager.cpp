#include <bits/stdc++.h>

#include "Headers/ScoreManager.hpp"

using namespace std;

ScoreManager::ScoreManager():
    current(0),
    score_saved(0)
{
    load_leaderboard();
}

void ScoreManager::reset()
{
    current = 0;
    score_saved = 0;
}

void ScoreManager::update(int x)
{
    current += x;
}

void ScoreManager::load_leaderboard()
{
    leaderboard.clear();
    
    fstream f("Leaderboard.txt", ios::in);

    unsigned int score;

    string name;

    while(f >> score >> name)
    {
        leaderboard.insert({score, name});
    }

    f.close();
}

void ScoreManager::save_leaderboard()
{
    fstream f("Leaderboard.txt", ios::out | ios::trunc);

    for(const auto& pair : leaderboard)
    {
        f << pair.first << " " << pair.second << "\n";
    }

    f.close();
}

void ScoreManager::add_score(unsigned int i_score, const std::string& i_name)
{
    if(i_score == 0) return;

    leaderboard.insert({i_score, i_name});

    if(leaderboard.size() > MAX_LEADERBOARD_SIZE)
    {
        leaderboard.erase(prev(leaderboard.end()));
    }
}

unsigned int ScoreManager::get_current_score()
{
    return current;
}

const std::multimap<unsigned int, std::string, std::greater<unsigned int>>& ScoreManager::get_leaderboard() const
{
    return leaderboard;
}

void ScoreManager::set_saved(bool i_saved)
{
    score_saved = i_saved;
}

bool ScoreManager::get_saved()
{
    return score_saved;
}

