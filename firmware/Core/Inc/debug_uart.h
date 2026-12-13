/* Polled, non-blocking text I/O on the debug UART (LPUART1). */
#ifndef DEBUG_UART_H
#define DEBUG_UART_H

#include <stdbool.h>
#include <stdint.h>

/* Room for two full status lines. */
#define DEBUG_UART_TX_BUF_LEN   1024U

/* Move at most one queued byte to the UART. Call on every main loop pass. */
void debug_uart_poll(void);

/* Queue text for sending. Returns false, and queues nothing, if it does not
 * fit behind what is still waiting. */
bool debug_uart_write(const char *text, uint32_t len);

/* Fetch one received byte if there is one. */
bool debug_uart_read(uint8_t *byte);

#endif /* DEBUG_UART_H */
