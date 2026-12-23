# Item Decoder (C++)

C++ decoder for Growtopia `items.dat`. The decoder API is in `item_decoder.h` and `item_decoder.cpp`; `example.cpp` contains a standalone example program.

## Requirements

- A C++17 compiler
- An `items.dat` file in the program's working directory

## Build and run the example

From this folder, compile the decoder and example together:

```sh
g++ -std=c++17 item_decoder.cpp example.cpp -o item_decoder_example
./item_decoder_example
```

On Windows PowerShell, run the executable with:

```powershell
g++ -std=c++17 item_decoder.cpp example.cpp -o item_decoder_example.exe
./item_decoder_example.exe
```

## Use the API

`load_from_file` and `load_from_memory` return `std::vector<Item>` by value. Item IDs are used as vector indices.

```cpp
#include "item_decoder.h"

#include <vector>

int main() {
    std::vector<Item> items = load_from_file("items.dat");
    const Item& item = items.at(0);
    // Read item.id, item.name, item.flags, and other fields.
}
```

`load_from_memory` accepts a `const std::vector<std::uint8_t>&` containing the complete file bytes. Loading errors and invalid item ID order are reported as exceptions.
