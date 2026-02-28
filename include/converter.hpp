#pragma once
#include <cstdint>
#include <iostream>
#include "immintrin.h"

static constexpr int OPTIQ_PRICE_OFFSET = 50;

enum Market
{
    LSE,
    OPTIQ
};

struct Market_data
{
    int64_t price;
    uint64_t quantity;
}__attribute__((packed));;

class Converter
{
    public:
        Converter () = default;

        Market_data convert_to_base(const int8_t* net_buf, const Market flag)
        {
            if (flag == Market::OPTIQ)
            {
                return normalize_optiq(net_buf);
            }
            Market_data mk;
            return mk;
        }

        Market_data normalize_optiq (const int8_t* net_buf)
        {
            const int8_t* window = net_buf + OPTIQ_PRICE_OFFSET;
            __m256i avx_register = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(window));
            __m256i mask = _mm256_setr_epi8
            (
                0, 1, 2, 3, 4, 5, 6, 7,
                8, 9, 10, 11, 12, 13, 14, 15,
                -1, -1, -1, -1, -1, -1, -1, -1,
                -1, -1, -1, -1, -1, -1, -1, -1
            );

            __m256i shuffled = _mm256_shuffle_epi8(avx_register, mask);

            Market_data tick;
            _mm_storeu_si128(reinterpret_cast<__m128i*>(&tick), _mm256_castsi256_si128(shuffled));
            return tick;
        }
};
