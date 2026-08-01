#include "entity.hpp"

PlayerRecord makeRecord(const Player& player)
{
    PlayerRecord record{};

    record.id = player.id;

    std::memset(record.username, 0, USERNAME_SIZE);
    std::memcpy(
        record.username,
        player.username.c_str(),
        player.username.size()
    );

    std::memset(record.email, 0, EMAIL_SIZE);
    std::memcpy(
        record.email,
        player.email.c_str(),
        player.email.size()
    );

    return record;
}

Player makePlayer(const PlayerRecord& record)
{
    Player player;

    player.id = record.id;

    player.username = record.username;
    player.email = record.email;

    return player;
}