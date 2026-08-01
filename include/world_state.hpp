#ifndef WORLD_STATE_HPP
#define WORLD_STATE_HPP

#include <vector>
#include "player.hpp"

class WorldState
{
    private:
        std::vector<Player> players;

    public:
        void addPlayer(const Player& player);
        const std::vector<Player>& getPlayers() const;
        bool playerExists(unsigned int id) const;
};

#endif