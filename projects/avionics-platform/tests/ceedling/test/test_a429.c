#include "unity.h"
#include "a429.h"

void setUp(void) {}
void tearDown(void) {}

void test_packs_and_unpacks_fields_with_odd_parity(void)
{
    const a429_fields_t input = { 0213U, 2U, UINT32_C(0x12345), 3U };
    a429_fields_t output = { 0U, 0U, 0U, 0U };
    uint32_t word = 0U;

    TEST_ASSERT_EQUAL(A429_STATUS_OK, a429_pack(&input, &word));
    TEST_ASSERT_TRUE(a429_has_odd_parity(word));
    TEST_ASSERT_EQUAL(A429_STATUS_OK, a429_unpack(word, &output));
    TEST_ASSERT_EQUAL_UINT8(input.label, output.label);
    TEST_ASSERT_EQUAL_UINT8(input.sdi, output.sdi);
    TEST_ASSERT_EQUAL_UINT32(input.data, output.data);
    TEST_ASSERT_EQUAL_UINT8(input.ssm, output.ssm);
}

void test_rejects_bad_parity_and_out_of_range_data(void)
{
    const a429_fields_t too_large = { 0U, 0U, A429_DATA_MAX + 1U, 0U };
    a429_fields_t output = { 0U, 0U, 0U, 0U };
    uint32_t word = 0U;

    TEST_ASSERT_EQUAL(A429_STATUS_RANGE, a429_pack(&too_large, &word));
    TEST_ASSERT_EQUAL(A429_STATUS_PARITY, a429_unpack(0U, &output));
}
