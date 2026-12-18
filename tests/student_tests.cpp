// Do not compile with -DNDEBUG.
#include <cassert>
#include <iostream>

#include "RoomDictionary.h"

int main()
{
    RoomDictionary rooms;
    assert(rooms.size() == 0 && rooms.bucketCount() == 7);
    assert(!rooms.find(5) && !rooms.erase(5) && rooms.size() == 0);
    assert(rooms.put(10, "Library") && rooms.put(17, "Tutoring"));
    assert(rooms.put(11, "Cafeteria") && rooms.put(24, "Computer Lab"));
    assert(rooms.size() == 4);
    assert(rooms.find(17) == "Tutoring" && !rooms.find(31));
    assert(!rooms.put(17, "Math Center") && rooms.size() == 4);
    assert(rooms.find(17) == "Math Center");
    assert(rooms.erase(17) && !rooms.find(17) && rooms.size() == 3);
    assert(rooms.find(10) == "Library" && rooms.find(24) == "Computer Lab");
    assert(!rooms.erase(17) && rooms.size() == 3);
    assert(rooms.put(17, "Advising") && rooms.find(17) == "Advising");
    assert(rooms.size() == 4);

    RoomDictionary three(3);
    assert(three.put(2, "a") && three.put(5, "b") && three.put(8, "c"));
    assert(three.erase(5) && three.find(2) == "a" && three.find(8) == "c");
    assert(three.bucketCount() == 3 && three.size() == 2);
    assert(three.put(0, "Zero") && three.find(0) == "Zero");
    assert(three.put(1, "") && three.find(1).has_value());
    assert(three.find(1)->empty());

    RoomDictionary one(1);
    assert(one.put(4, "Gym") && one.put(9, "Lab"));
    assert(one.erase(4) && one.size() == 1 && one.find(9) == "Lab");
    assert(one.put(4, "Pool") && one.size() == 2 && one.find(9) == "Lab");
    std::cout << "All student tests passed\n";
}
