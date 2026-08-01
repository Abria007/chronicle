#ifndef ENTITY_HPP
#define ENTITY_HPP

#include <cstdint>
#include <cstring>
#include "player.hpp"

constexpr uint32_t USERNAME_SIZE = 32;
constexpr uint32_t EMAIL_SIZE = 255;

constexpr uint32_t ENTITY_SIZE =
    sizeof(uint32_t) + USERNAME_SIZE + EMAIL_SIZE;

struct __attribute__((packed)) PlayerRecord
{
    uint32_t id;
    char username[USERNAME_SIZE];
    char email[EMAIL_SIZE];
};

static_assert(sizeof(PlayerRecord) == ENTITY_SIZE,
              "PlayerRecord must be exactly 291 bytes");

PlayerRecord makeRecord(const Player& player);
Player makePlayer(const PlayerRecord& record);

#endif