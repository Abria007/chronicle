#include "world_state.hpp"
#include "entity.hpp"

WorldState::WorldState(const std::string& filename): pager(filename)
{
}
void WorldState::addPlayer(const Player& player)
{
    players.push_back(player);
}

const std::vector<Player>& WorldState::getPlayers() const
{
    return players;
}

bool WorldState::playerExists(unsigned int id) const
{
    for(const auto& player : players)
    {
        if(player.id == id)
        {
            return true;
        }
    }

    return false;
}
void WorldState::load()
{
}

void WorldState::save()
{
}

const std::string& WorldState::getFilename() const
{
    return pager.getFilename();
}