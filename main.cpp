#include <iostream>
#include <string>

#include "RoomDictionary.h"

namespace
{
    void find(const RoomDictionary& rooms, unsigned key)
    {
        const auto value = rooms.find(key);
        std::cout << "Find " << key << ": " << (value ? *value : "(no value)") << '\n';
    }

    void put(RoomDictionary& rooms, unsigned key, const std::string& value)
    {
        const bool added = rooms.put(key, value);
        std::cout << "Put " << key << " (" << value << "), home bucket " << key % rooms.bucketCount() << ": "
                  << (added ? "true" : "false") << ", size " << rooms.size() << '\n';
    }

    void erase(RoomDictionary& rooms, unsigned key)
    {
        const bool removed = rooms.erase(key);
        std::cout << "Erase " << key << ": " << (removed ? "true" : "false") << ", size " << rooms.size() << '\n';
    }
}

int main()
{
    RoomDictionary rooms;
    std::cout << "Initial size: " << rooms.size() << '\n';

    put(rooms, 10, "Library");
    put(rooms, 17, "Tutoring");
    put(rooms, 11, "Cafeteria");
    put(rooms, 24, "Computer Lab");
    find(rooms, 17);
    find(rooms, 31);
    put(rooms, 17, "Math Center");
    find(rooms, 17);
    erase(rooms, 17);
    find(rooms, 17);
    find(rooms, 10);
    find(rooms, 24);
    erase(rooms, 17);
    put(rooms, 17, "Advising");
    find(rooms, 17);
    return 0;
}
