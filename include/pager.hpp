#ifndef PAGER_HPP
#define PAGER_HPP

#include "entity.hpp"

#include <array>
#include <cstdint>
#include <fstream>
#include <memory>
#include <string>

constexpr uint32_t PAGE_SIZE = 4096;
constexpr uint32_t ENTITIES_PER_PAGE = PAGE_SIZE / ENTITY_SIZE;
constexpr uint32_t MAX_PAGES = 100;
constexpr uint32_t MAX_ENTITIES = ENTITIES_PER_PAGE * MAX_PAGES;

class Pager
{
public:
    explicit Pager(const std::string& filename);
    ~Pager();

    char* getPage(uint32_t pageNumber);

    void flush();
    void close();
    
    const std::string& getFilename() const;

private:
    std::fstream file;
    std::string filename;

    std::array<std::unique_ptr<char[]>, MAX_PAGES> pages;
    uint32_t getFileSize() const;
    const std::string& getFilename() const;
};

#endif