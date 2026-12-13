/* Polled, non-blocking text I/O on the debug UART (LPUART1). */
#include "debug_uart.h"
#include "main.h"

extern UART_HandleTypeDef hlpuart1;

/* The LPUART interrupt is not enabled in CubeMX, so I poll the flags from the
 * main loop. The loop spins far faster than the 87 us a byte takes at
 * 115200, so this keeps up. Everything here runs in main context only. */
static uint8_t tx_buf[DEBUG_UART_TX_BUF_LEN];
static uint32_t tx_head;    /* next free slot */
static uint32_t tx_tail;    /* next byte to send */
static uint32_t tx_used;

void debug_uart_poll(void)
{
    if (tx_used == 0U || !__HAL_UART_GET_FLAG(&hlpuart1, UART_FLAG_TXE)) {
        return;
    }

    hlpuart1.Instance->TDR = tx_buf[tx_tail];
    tx_tail = (tx_tail + 1U) % DEBUG_UART_TX_BUF_LEN;
    tx_used--;
}

bool debug_uart_write(const char *text, uint32_t len)
{
    if (len > DEBUG_UART_TX_BUF_LEN - tx_used) {
        return false;
    }

    for (uint32_t i = 0U; i < len; i++) {
        tx_buf[tx_head] = (uint8_t)text[i];
        tx_head = (tx_head + 1U) % DEBUG_UART_TX_BUF_LEN;
    }
    tx_used += len;
    return true;
}

bool debug_uart_read(uint8_t *byte)
{
    uint32_t isr = hlpuart1.Instance->ISR;
    uint32_t errors = isr & (UART_FLAG_ORE | UART_FLAG_NE | UART_FLAG_FE);
    bool have_byte = (isr & UART_FLAG_RXNE) != 0U;

    if (have_byte) {
        *byte = (uint8_t)(hlpuart1.Instance->RDR & 0xFFU);
    }
    if (errors != 0U) {
        __HAL_UART_CLEAR_FLAG(&hlpuart1, UART_CLEAR_OREF | UART_CLEAR_NEF | UART_CLEAR_FEF);
    }

    /* A byte that came in with a framing or noise error is line garbage, for
     * example from an unconnected Rx pin. I do not want that to arm anything. */
    if ((isr & (UART_FLAG_NE | UART_FLAG_FE)) != 0U) {
        return false;
    }
    return have_byte;
}
