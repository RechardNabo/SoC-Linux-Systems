#ifndef A429_H
#define A429_H

#include <stdbool.h>
#include <stdint.h>

#define A429_DATA_BITS 19U
#define A429_DATA_MAX ((UINT32_C(1) << A429_DATA_BITS) - UINT32_C(1))
#define A429_SDI_MAX 3U
#define A429_SSM_MAX 3U
#define A429_SEQUENCE_BITS 32U

/*
 * Canonical host-word layout used by this training codec:
 * uint32 bit index 0 corresponds to ARINC bit number 1.
 *   bits 0..7   label numeric value
 *   bits 8..9   SDI
 *   bits 10..28 data
 *   bits 29..30 SSM
 *   bit 31      odd parity bit
 *
 * This is a logical protocol representation, not a claim that the uint32 can
 * be shifted directly onto an ARINC 429 transmitter. Use the wire-order helper
 * when generating or validating a serial bit sequence.
 */
typedef enum {
    A429_STATUS_OK = 0,
    A429_STATUS_NULL_ARG = -1,
    A429_STATUS_RANGE = -2,
    A429_STATUS_PARITY = -3
} a429_status_t;

typedef struct {
    uint8_t label;
    uint8_t sdi;
    uint32_t data;
    uint8_t ssm;
} a429_fields_t;

a429_status_t a429_pack(const a429_fields_t *fields, uint32_t *word_out);
a429_status_t a429_unpack(uint32_t word, a429_fields_t *fields_out);
bool a429_has_odd_parity(uint32_t word);
uint8_t a429_reverse8(uint8_t value);
a429_status_t a429_wire_bit_index(uint8_t sequence_index, uint8_t *bit_index_out);
a429_status_t a429_extract_wire_bit(uint32_t word, uint8_t sequence_index,
                                    bool *bit_out);

#endif
