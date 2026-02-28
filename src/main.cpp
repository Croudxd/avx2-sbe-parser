#include "../include/converter.hpp"
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstring>


int main() {

    Converter conv;
    std::vector<int8_t> fake_buffer(100, 0);

    int64_t fake_price = 0x1122334455667788;
    std::memcpy(&fake_buffer[50], &fake_price, sizeof(fake_price));

    uint64_t fake_qty = 170; // 0xAA
    std::memcpy(&fake_buffer[58], &fake_qty, sizeof(fake_qty));

    Market_data result = conv.normalize_optiq(fake_buffer.data());

    std::cout << std::hex << "Extracted Price: 0x" << result.price << std::dec << std::endl;
    std::cout << "Extracted Qty:   " << result.quantity << std::endl;

    return 0;
}
