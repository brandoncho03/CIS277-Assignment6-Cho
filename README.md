# CIS-277 Assignment 6: Room Directory

## Student

Brandon Cho

## Design

My own design. 

### Initial plan

- **Bucket:** key % bucketCount().
- **Collision or repeat:** a collision is a different key with the same bucket
  index. A repeat is a key already in that bucket.
- **Find:** compare the key with each entry in its bucket only.
- **Update:** replace the value of the matching entry.
- **Erase:** remove only the matching element from the bucket's vector. The others
  stay, shifting forward if needed.
- **Count:** +1 when a new key is inserted, -1 when a key is removed, unchanged on
  updates, lookups and failed erases.

### Predictions

10 % 7 = 3, 17 % 7 = 3, 11 % 7 = 4, 24 % 7 = 3.

| Bucket | After four inserts | After updating 17 | After erasing 17 |
| 0 | empty | empty | empty |
| 1 | empty | empty | empty |
| 2 | empty | empty | empty |
| 3 | (10, Library), (17, Tutoring), (24, Computer Lab) | (10, Library), (17, Math Center), (24, Computer Lab) | (10, Library), (24, Computer Lab) |
| 4 | (11, Cafeteria) | (11, Cafeteria) | (11, Cafeteria) |
| 5 | empty | empty | empty |
| 6 | empty | empty | empty |

## How to Compile

```
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp RoomDictionary.cpp -o room_directory
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp RoomDictionary.cpp -o student_tests
```

## How to Run

```
./room_directory
./student_tests
python3 validate.py
```

## Tests and Results

| Input vs Expected vs Actual vs Result |
| Insert 10, 17, 11, 24 | All true, size 4 | Same | Pass |
| Find 17; find 31 | Tutoring; no value | Same | Pass |
| Put 17 Math Center | False, new value, size 4 | Same | Pass |
| Erase 17, then erase again | True, then false; size 3; 10 and 24 remain | Same | Pass |
| Put 17 Advising | True, size 4 | Same | Pass |
| New directory: find and erase 5 | No value; false; size 0 | Same | Pass |
| 3 buckets: keys 2, 5, 8, erase 5 | 2 and 8 remain; bucketCount 3 | Same | Pass |
| Key 0; empty string value | Both stored and found | Same | Pass |
| Own case: 1 bucket, keys 4 and 9, erase 4, reinsert | Size 1 then 2; 9 unaffected | Same | Pass |
| validate.py | All public checks pass | All passed | Pass |

## Analysis Questions

**1. Collisions.** 10, 17 and 24 all give remainder 3; 11 gives 4. These are
different keys, so all are stored. Inserting 17 twice is one key, so the second
put replaces its value and the size does not change.

**2. Deleting 17.** In RoomDictionary::erase, the loop looks only in bucket 3
and calls bucket.erase on the entry whose key equals 17. The entries for 10
and 24 are not removed; 24 shifts forward one position in the vector.

**3. Linear probing.** 10 goes to slot 3. 17 finds 3 full and uses 4. 11 finds 4
full and uses 5. 24 finds 3, 4 and 5 full and uses 6.

| Slot | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
| Before | empty | empty | empty | 10 | 17 | 11 | 24 |
| After deleting 17 | empty | empty | empty | 10 | tombstone | 11 | 24 |

Lookup of 24 checks slot 3 (10), 4 (tombstone), 5 (11) and 6 (found). It pases
the tombstone because a key inserted earlier may lie beyond it. Treating it as
empty would wrongly report 24 as missing.

**4. Load factor and performance.** alpha = 4 / 7, about 0.57. With a
well-distributed hash and bounded load factor, put, find and erase
take expected O(1) time which depends on the value's length. If all keys collide they take O(n). 
Capacity here is fixed, so alpha = n / m keeps growing and the expected cost is O(1 + n/m). size and
bucketCount are O(1). The table uses O(n + m) space plus the characters in the values.

## Reused Code

No classroom example code was reused and I used RoomDictionary.h for the supplied header.

## AI Use

I did use Claude and ChatGPT to guide me with questions and help me think of test scenarios. To better visualize for example,
I used ChatGPT to give me more examples to look at and I used that code to help me write my own. it even gave me a practice quiz
which helped me understand a bit better. 
