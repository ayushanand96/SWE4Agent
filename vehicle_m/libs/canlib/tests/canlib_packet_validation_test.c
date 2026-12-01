#include <assert.h>
#include <stdio.h>
#include <string.h>
/* Exercise the actual private receive callback without exporting a new API. */
#include "../src/canlib.c"

static int token;
static cbFuncType *receive_callback;
static unsigned int received_calls;
static uint8_t received_num;
static struct canfd_frame received[CANLIB_MAX_DATANUM];
static unsigned int sent_calls;
static uint8_t sent[CANLIB_MAX_DATASIZE];
static uint32_t sent_length;
static unsigned int checks;
static int start_fails;
static int stop_result;
static int send_result;
#define CHECK(c) do { ++checks; if (!(c)) { \
    fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #c); return 1; \
} } while (0)
void *UsrCmmStartCan(cbFuncType *callback) {
    receive_callback = callback;
    return start_fails != 0 ? NULL : &token;
}
int UsrCmmStop(void *userdata) { (void)userdata; return stop_result; }
int UsrCmmSend(void *userdata, uint32_t category, uint32_t opc,
               uint32_t opcExt, uint8_t *data, uint32_t length)
{
    (void)userdata; (void)category; (void)opc; (void)opcExt;
    assert(length <= sizeof(sent));
    (void)memcpy(sent, data, length);
    sent_length = length;
    ++sent_calls;
    return send_result;
}
static void client_callback(struct canfd_frame *frames, uint8_t num)
{
    assert(num <= CANLIB_MAX_DATANUM);
    ++received_calls;
    received_num = num;
    (void)memcpy(received, frames, (size_t)num * sizeof(*frames));
}
static void deliver(uint8_t *packet, uint32_t size)
{
    received_calls = 0U;
    receive_callback(&token, CANLIB_CMD_CATEGORY, CANLIB_CMD_RCV_OPT,
                     CANLIB_CMD_OPT_EXT, packet, size);
}
/* Encode independent expected wire ID examples using the established format. */
static uint32_t append_record(uint8_t *packet, uint32_t offset, uint32_t wire_id,
                              uint8_t size, uint8_t first)
{
    packet[offset] = (uint8_t)(wire_id >> 24U);
    packet[offset + 1U] = (uint8_t)(wire_id >> 16U);
    packet[offset + 2U] = (uint8_t)(wire_id >> 8U);
    packet[offset + 3U] = (uint8_t)wire_id;
    packet[offset + 4U] = size;
    for (uint8_t i = 0U; i < size; ++i) { packet[offset + 5U + i] = (uint8_t)(first + i); }
    return offset + 5U + size;
}
int main(void)
{
    /* Interface lifecycle failures and a deliberately absent callback. */
    CHECK(canlib_createInterface(NULL) == &token);
    uint8_t empty_packet[] = {0U};
    canlib_callback(&token, CANLIB_CMD_CATEGORY, CANLIB_CMD_RCV_OPT,
                    CANLIB_CMD_OPT_EXT, empty_packet, sizeof(empty_packet));
    CHECK(canlib_destroyInterface(&token) == CANLIB_SUCCESS);
    start_fails = 1;
    CHECK(canlib_createInterface(client_callback) == NULL);
    start_fails = 0;

    CHECK(canlib_createInterface(client_callback) == &token);
    CHECK(receive_callback != NULL);
    deliver(NULL, 0U); CHECK(received_calls == 0U);
    uint8_t packet[CANLIB_MAX_DATASIZE + 1U] = {0};
    deliver(packet, 0U); CHECK(received_calls == 0U);
    deliver(packet, sizeof(packet)); CHECK(received_calls == 0U);
    packet[0] = 0U; deliver(packet, 1U); CHECK(received_calls == 0U);
    packet[0] = 85U; deliver(packet, 1U); CHECK(received_calls == 0U);
    packet[0] = 1U;
    for (uint32_t len = 1U; len <= 5U; ++len) {
        uint8_t *exact = malloc(len);
        CHECK(exact != NULL);
        (void)memcpy(exact, packet, len); deliver(exact, len);
        CHECK(received_calls == 0U); free(exact);
    }
    /* Known standard ID 0x098; its wire representation is 0x09800000. */
    uint32_t length = append_record(packet, 1U, 0x09800000U, 8U, 0x20U);
    for (uint32_t len = 1U; len < length; ++len) {
        uint8_t *exact = malloc(len); CHECK(exact != NULL);
        (void)memcpy(exact, packet, len); deliver(exact, len);
        CHECK(received_calls == 0U); free(exact);
    }
    deliver(packet, length);
    CHECK(received_calls == 1U && received_num == 1U);
    CHECK(received[0].can_id == 0x098U && received[0].flags == 0U);
    CHECK(received[0].len == 8U && received[0].data[7] == 0x27U);
    /* Existing extended-ID encoding for Honda reverse 0x11F81040. */
    const uint32_t extended_wire = ((0x11F81040U & ~0x0003FFFFU) << 2U) |
                                    (0x11F81040U & 0x0003FFFFU) | CAN_EFF_FLAG;
    for (uint8_t size = 0U; size <= 64U; ++size) {
        packet[0] = 1U;
        length = append_record(packet, 1U, extended_wire, size, 1U);
        deliver(packet, length);
        CHECK(received_calls == 1U && received_num == 1U);
        CHECK(received[0].can_id == 0x11F81040U && received[0].flags == 1U);
        CHECK(received[0].len == size);
        if (size != 0U) { CHECK(received[0].data[size - 1U] == size); }
    }
    packet[0] = 1U; packet[5] = 65U;
    deliver(packet, 71U); CHECK(received_calls == 0U);
    /* A valid first record cannot be delivered if a later record is truncated. */
    packet[0] = 2U;
    length = append_record(packet, 1U, 0x09800000U, 2U, 0x12U);
    length = append_record(packet, length, extended_wire, 8U, 0x10U);
    deliver(packet, length - 1U); CHECK(received_calls == 0U);
    deliver(packet, length); CHECK(received_calls == 1U && received_num == 2U);
    /* Preserve acceptance of trailing transport bytes, pending padding specification. */
    packet[length] = 0xAAU; deliver(packet, length + 1U);
    CHECK(received_calls == 1U && received_num == 2U);
    /* Maximum permitted count, including accepted zero-length CAN payloads. */
    packet[0] = CANLIB_MAX_DATANUM; length = 1U;
    for (uint8_t i = 0U; i < CANLIB_MAX_DATANUM; ++i) {
        length = append_record(packet, length, 0x09800000U, 0U, 0U);
    }
    deliver(packet, length); CHECK(received_calls == 1U && received_num == 84U);
    received_calls = 0U;
    receive_callback(&token, 0U, CANLIB_CMD_RCV_OPT, 0U, packet, length);
    CHECK(received_calls == 0U);
    receive_callback(NULL, CANLIB_CMD_CATEGORY, CANLIB_CMD_RCV_OPT,
                     CANLIB_CMD_OPT_EXT, packet, length);
    CHECK(received_calls == 0U);
    receive_callback(&token, CANLIB_CMD_CATEGORY, 0U,
                     CANLIB_CMD_OPT_EXT, packet, length);
    CHECK(received_calls == 0U);
    receive_callback(&token, CANLIB_CMD_CATEGORY, CANLIB_CMD_RCV_OPT,
                     1U, packet, length);
    CHECK(received_calls == 0U);
    /* Transmit wire format and invalid-input protection. */
    struct canfd_frame frame = {0}; frame.can_id = 0x098U; frame.len = 2U;
    frame.data[0] = 0x12U; frame.data[1] = 0x34U;
    CHECK(canlib_write(&token, CANLIB_NORMAL_SEND, &frame, 1U) == CANLIB_SUCCESS);
    CHECK(sent_calls == 1U && sent_length == 9U);
    const uint8_t expected[] = {0U, 1U, 0x09U, 0x80U, 0U, 0U, 2U, 0x12U, 0x34U};
    CHECK(memcmp(sent, expected, sizeof(expected)) == 0);
    CHECK(canlib_write(NULL, CANLIB_NORMAL_SEND, &frame, 1U) == CANLIB_FAILURE);
    CHECK(canlib_write(&token, CANLIB_NORMAL_SEND, NULL, 0U) == CANLIB_SUCCESS);
    CHECK(sent_length == 2U && sent[0] == 0U && sent[1] == 0U);
    CHECK(canlib_write(&token, CANLIB_MULTIPLEXOR_SEND, &frame, 1U) ==
          CANLIB_SUCCESS);
    CHECK(sent[0] == 0x40U);
    CHECK(canlib_write(&token, 99, &frame, 1U) == CANLIB_FAILURE);
    CHECK(canlib_write(&token, CANLIB_NORMAL_SEND, &frame, 85U) ==
          CANLIB_FAILURE);
    frame.len = 64U;
    struct canfd_frame maximum_frames[CANLIB_MAX_DATANUM] = {{0}};
    for (size_t index = 0U; index < CANLIB_MAX_DATANUM; ++index) {
        maximum_frames[index].len = 64U;
    }
    CHECK(canlib_write(&token, CANLIB_NORMAL_SEND, maximum_frames,
                       CANLIB_MAX_DATANUM) == CANLIB_FAILURE);
    send_result = -1;
    CHECK(canlib_write(&token, CANLIB_NORMAL_SEND, &frame, 1U) ==
          CANLIB_FAILURE);
    send_result = 0;
    /* Deterministic malformed-input stress, exact allocation for each length. */
    uint32_t random = 0x12345678U;
    for (unsigned int n = 0U; n < 25000U; ++n) {
        random = random * 1664525U + 1013904223U;
        const uint32_t size = random % (CANLIB_MAX_DATASIZE + 1U);
        uint8_t *exact = malloc(size == 0U ? 1U : size); CHECK(exact != NULL);
        for (uint32_t i = 0U; i < size; ++i) {
            random = random * 1664525U + 1013904223U;
            exact[i] = (uint8_t)(random >> 24U);
        }
        deliver(exact, size);
        CHECK(received_calls <= 1U);
        if (received_calls != 0U) {
            CHECK(received_num > 0U && received_num <= CANLIB_MAX_DATANUM);
            for (uint8_t i = 0U; i < received_num; ++i) { CHECK(received[i].len <= 64U); }
        }
        free(exact);
    }
    CHECK(canlib_destroyInterface(NULL) == CANLIB_FAILURE);
    stop_result = -1;
    CHECK(canlib_destroyInterface(&token) == CANLIB_FAILURE);
    stop_result = 0;
    CHECK(canlib_destroyInterface(&token) == CANLIB_SUCCESS);
    CHECK(canlib_destroyInterface(&token) == CANLIB_FAILURE);
    printf("PASS: %u CAN packet validation and wire-format checks (controlled USRCMM)\n", checks);
    return 0;
}
