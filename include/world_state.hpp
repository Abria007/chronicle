#ifndef WORLD_STATE_HPP
#define WORLD_STATE_HPP

#include <string>
#include <vector>

#include "pager.hpp"
#include "player.hpp"

class WorldState
{
private:
    std::vector<Player> players;
    Pager pager;

public:
    explicit WorldState(const std::string& filename);

    void addPlayer(const Player& player);
    const std::vector<Player>& getPlayers() const;
    bool playerExists(unsigned int id) const;

    void load();
    void save();

    const std::string& getFilename() const;
};

#endif