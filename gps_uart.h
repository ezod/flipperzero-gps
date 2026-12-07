#pragma once

#include <furi_hal.h>
#include <notification/notification_messages.h>

#define RX_BUF_SIZE 1024

static const int gps_baudrates[6] = {4800, 9600, 19200, 38400, 57600, 115200};
static int current_gps_baudrate = 1;

// Selectable UART: pins 13/14 (USART) or 15/16 (LPUART).
static const FuriHalSerialId gps_uart_channels[2] = {
    FuriHalSerialIdUsart,
    FuriHalSerialIdLpuart,
};
static const char* const gps_uart_channel_names[2] = {
    "13,14 (USART)",
    "15,16 (LPUART)",
};
static int current_gps_uart_channel = 0;

typedef struct {
    bool valid;
    float latitude;
    float longitude;
    float speed;
    float course;
    float altitude;
    char altitude_units;
    int fix_quality;
    int satellites_tracked;
    int time_hours;
    int time_minutes;
    int time_seconds;
} GpsStatus;

typedef enum { KNOTS, KPH, MPH, INVALID } SpeedUnit;

typedef struct {
    FuriMutex* mutex;
    FuriThread* thread;
    FuriStreamBuffer* rx_stream;
    uint8_t rx_buf[RX_BUF_SIZE];

    NotificationApp* notifications;
    uint32_t baudrate;
    bool changing_baudrate;
    FuriHalSerialId uart_channel;
    bool changing_uart;
    bool backlight_on;
    SpeedUnit speed_units;

    FuriHalSerialHandle* serial_handle;

    GpsStatus status;
} GpsUart;

void gps_uart_init_thread(GpsUart* gps_uart);
void gps_uart_deinit_thread(GpsUart* gps_uart);

GpsUart* gps_uart_enable();

void gps_uart_disable(GpsUart* gps_uart);
