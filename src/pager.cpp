#include "pager.hpp"
#include <cstring>

Pager::Pager(const std::string& filename)
    : filename(filename)
{
    file.open(filename,
              std::ios::in |
              std::ios::out |
              std::ios::binary);

    if (!file.is_open())
    {
        std::ofstream create(filename, std::ios::binary);
        create.close();

        file.open(filename,
                  std::ios::in |
                  std::ios::out |
                  std::ios::binary);
    }
}

Pager::~Pager()
{
    close();
}

char* Pager::getPage(uint32_t pageNumber)
{
    if (pageNumber >= MAX_PAGES)
    {
        return nullptr;
    }

    if (!pages[pageNumber])
    {
        pages[pageNumber] = std::make_unique<char[]>(PAGE_SIZE);

        std::memset(pages[pageNumber].get(), 0, PAGE_SIZE);

        file.seekg(0, std::ios::end);
        std::streamoff fileSize = file.tellg();

        std::streamoff pageOffset =
            static_cast<std::streamoff>(pageNumber) * PAGE_SIZE;

        if (pageOffset < fileSize)
        {
            file.seekg(pageOffset);
            file.read(pages[pageNumber].get(), PAGE_SIZE);
        }
    }

    return pages[pageNumber].get();
}

void Pager::flush()
{
    for (uint32_t page = 0; page < MAX_PAGES; page++)
    {
        if (!pages[page])
        {
            continue;
        }

        file.seekp(page * PAGE_SIZE);

        file.write(
            pages[page].get(),
            PAGE_SIZE
        );
    }

    file.flush();
}

void Pager::close()
{
    flush();

    if (file.is_open())
    {
        file.close();
    }
}

const std::string& Pager::getFilename() const
{
    return filename;
}