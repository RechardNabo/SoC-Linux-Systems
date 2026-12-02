#include <stdio.h>
#include "a429.h"

static unsigned int failures = 0U;

#define CHECK(condition) do { \
    if (!(condition)) { \
        failures++; \
        printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #condition); \
    } \
} while (0)

static void test_pack_places_fields_in_canonical_positions(void)
{
    /* TEST-A429-001: canonical field placement. */
    a429_fields_t fields = { 0213U, 2U, UINT32_C(0x12345), 3U };
    uint32_t word = 0U;

    CHECK(a429_pack(&fields, &word) == A429_STATUS_OK);
    CHECK((word & UINT32_C(0xff)) == UINT32_C(0213));
    CHECK(((word >> 8U) & UINT32_C(0x3)) == 2U);
    CHECK(((word >> 10U) & A429_DATA_MAX) == UINT32_C(0x12345));
    CHECK(((word >> 29U) & UINT32_C(0x3)) == 3U);
}

static void test_pack_unpack_round_trip(void)
{
    /* TEST-A429-002: valid word round trip. */
    a429_fields_t input = { 0100U, 1U, UINT32_C(0x2aaaa), 2U };
    a429_fields_t output = { 0U, 0U, 0U, 0U };
    uint32_t word = 0U;

    CHECK(a429_pack(&input, &word) == A429_STATUS_OK);
    CHECK(a429_unpack(word, &output) == A429_STATUS_OK);
    CHECK(output.label == input.label);
    CHECK(output.sdi == input.sdi);
    CHECK(output.data == input.data);
    CHECK(output.ssm == input.ssm);
}

static void test_invalid_inputs_are_rejected(void)
{
    /* TEST-A429-003: null and out-of-range input rejection. */
    a429_fields_t fields = { 0U, 4U, 0U, 0U };
    uint32_t word = 0U;

    CHECK(a429_pack(0, &word) == A429_STATUS_NULL_ARG);
    CHECK(a429_pack(&fields, 0) == A429_STATUS_NULL_ARG);
    CHECK(a429_pack(&fields, &word) == A429_STATUS_RANGE);
    fields.sdi = 0U;
    fields.data = A429_DATA_MAX + 1U;
    CHECK(a429_pack(&fields, &word) == A429_STATUS_RANGE);
    fields.data = 0U;
    fields.ssm = 4U;
    CHECK(a429_pack(&fields, &word) == A429_STATUS_RANGE);
    CHECK(a429_unpack(0U, 0) == A429_STATUS_NULL_ARG);
}

static void test_odd_parity_is_generated_and_checked(void)
{
    /* TEST-A429-004: odd parity generation and corruption detection. */
    a429_fields_t zero_fields = { 0U, 0U, 0U, 0U };
    a429_fields_t output = { 0U, 0U, 0U, 0U };
    uint32_t word = 0U;

    CHECK(a429_pack(&zero_fields, &word) == A429_STATUS_OK);
    CHECK(word == UINT32_C(0x80000000));
    CHECK(a429_has_odd_parity(word));
    CHECK(!a429_has_odd_parity(0U));
    CHECK(a429_unpack(0U, &output) == A429_STATUS_PARITY);
}

static void test_wire_order_is_explicit(void)
{
    /* TEST-A429-005: label bits sequence MSB-first; later bits ascending. */
    uint8_t bit_index = 0U;
    bool bit = false;
    unsigned int sequence;

    for (sequence = 0U; sequence < 8U; sequence++) {
        CHECK(a429_wire_bit_index((uint8_t)sequence, &bit_index) == A429_STATUS_OK);
        CHECK(bit_index == (uint8_t)(7U - sequence));
    }
    for (sequence = 8U; sequence < 32U; sequence++) {
        CHECK(a429_wire_bit_index((uint8_t)sequence, &bit_index) == A429_STATUS_OK);
        CHECK(bit_index == (uint8_t)sequence);
    }

    CHECK(a429_extract_wire_bit(UINT32_C(0x80), 0U, &bit) == A429_STATUS_OK);
    CHECK(bit);
    CHECK(a429_extract_wire_bit(UINT32_C(0x80), 1U, &bit) == A429_STATUS_OK);
    CHECK(!bit);
    CHECK(a429_wire_bit_index(32U, &bit_index) == A429_STATUS_RANGE);
}

static void test_reverse8_is_bit_exact(void)
{
    /* TEST-A429-006: bit-exact 8-bit reversal helper. */
    CHECK(a429_reverse8(0x00U) == 0x00U);
    CHECK(a429_reverse8(0x01U) == 0x80U);
    CHECK(a429_reverse8(0x8bU) == 0xd1U);
    CHECK(a429_reverse8(0xffU) == 0xffU);
}

int main(void)
{
    test_pack_places_fields_in_canonical_positions();
    test_pack_unpack_round_trip();
    test_invalid_inputs_are_rejected();
    test_odd_parity_is_generated_and_checked();
    test_wire_order_is_explicit();
    test_reverse8_is_bit_exact();

    if (failures != 0U) {
        printf("test_a429: %u failure(s)\n", failures);
        return 1;
    }
    printf("test_a429: 6 tests passed\n");
    return 0;
}
