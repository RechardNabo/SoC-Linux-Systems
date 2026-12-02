#include "a429.h"

#define A429_LABEL_MASK UINT32_C(0x000000ff)
#define A429_SDI_MASK UINT32_C(0x00000003)
#define A429_SSM_MASK UINT32_C(0x00000003)
#define A429_PARITY_BIT UINT32_C(0x80000000)
#define A429_NON_PARITY_MASK UINT32_C(0x7fffffff)

static uint8_t a429_popcount32(uint32_t value)
{
    uint8_t count = 0U;
    uint8_t index;

    for (index = 0U; index < 32U; index++) {
        if ((value & (UINT32_C(1) << index)) != 0U) {
            count++;
        }
    }
    return count;
}

bool a429_has_odd_parity(uint32_t word)
{
    return (a429_popcount32(word) % 2U) == 1U;
}

a429_status_t a429_pack(const a429_fields_t *fields, uint32_t *word_out)
{
    uint32_t word;

    if ((fields == 0) || (word_out == 0)) {
        return A429_STATUS_NULL_ARG;
    }
    if ((fields->sdi > A429_SDI_MAX) ||
        (fields->ssm > A429_SSM_MAX) ||
        (fields->data > A429_DATA_MAX)) {
        return A429_STATUS_RANGE;
    }

    word = (uint32_t)fields->label & A429_LABEL_MASK;
    word |= ((uint32_t)fields->sdi & A429_SDI_MASK) << 8U;
    word |= (fields->data & A429_DATA_MAX) << 10U;
    word |= ((uint32_t)fields->ssm & A429_SSM_MASK) << 29U;

    if ((a429_popcount32(word & A429_NON_PARITY_MASK) % 2U) == 0U) {
        word |= A429_PARITY_BIT;
    }

    *word_out = word;
    return A429_STATUS_OK;
}

a429_status_t a429_unpack(uint32_t word, a429_fields_t *fields_out)
{
    if (fields_out == 0) {
        return A429_STATUS_NULL_ARG;
    }
    if (!a429_has_odd_parity(word)) {
        return A429_STATUS_PARITY;
    }

    fields_out->label = (uint8_t)(word & A429_LABEL_MASK);
    fields_out->sdi = (uint8_t)((word >> 8U) & A429_SDI_MASK);
    fields_out->data = (word >> 10U) & A429_DATA_MAX;
    fields_out->ssm = (uint8_t)((word >> 29U) & A429_SSM_MASK);
    return A429_STATUS_OK;
}

uint8_t a429_reverse8(uint8_t value)
{
    uint8_t reversed = 0U;
    uint8_t index;

    for (index = 0U; index < 8U; index++) {
        if ((value & (uint8_t)(UINT32_C(1) << index)) != 0U) {
            reversed = (uint8_t)(reversed | (uint8_t)(UINT32_C(1) << (7U - index)));
        }
    }
    return reversed;
}

a429_status_t a429_wire_bit_index(uint8_t sequence_index, uint8_t *bit_index_out)
{
    if (bit_index_out == 0) {
        return A429_STATUS_NULL_ARG;
    }
    if (sequence_index >= A429_SEQUENCE_BITS) {
        return A429_STATUS_RANGE;
    }

    if (sequence_index < 8U) {
        *bit_index_out = (uint8_t)(7U - sequence_index);
    } else {
        *bit_index_out = sequence_index;
    }
    return A429_STATUS_OK;
}

a429_status_t a429_extract_wire_bit(uint32_t word, uint8_t sequence_index,
                                    bool *bit_out)
{
    uint8_t bit_index = 0U;
    a429_status_t status;

    if (bit_out == 0) {
        return A429_STATUS_NULL_ARG;
    }

    status = a429_wire_bit_index(sequence_index, &bit_index);
    if (status != A429_STATUS_OK) {
        return status;
    }

    *bit_out = ((word & (UINT32_C(1) << bit_index)) != 0U);
    return A429_STATUS_OK;
}
