#include "world_state.hpp"

void WorldState::addPlayer(const Player& player)
{
    players.push_back(player);
}

const std::vector<Player>& WorldState::getPlayers() const
{
    return players;
}