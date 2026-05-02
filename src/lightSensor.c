#include "stm32f10x.h"
#include "lightSensor.h"
#include "I2C.h"
#include "delay.h"

// ─── Init ─────────────────────────────────────────────────────────────────
void BH1750_init(void)
{
    // Power ON
    i2c_waitForReady();
    i2c_sendStart();
    i2c_sendAddrForWrite(BH1750_ADDR);
    i2c_sendData(BH1750_POWER_ON);
    i2c_sendStop();
    delay_ms(10);

    // Set Continuous High-Resolution Mode
    i2c_waitForReady();
    i2c_sendStart();
    i2c_sendAddrForWrite(BH1750_ADDR);
    i2c_sendData(BH1750_CONT_HRES);
    i2c_sendStop();
    delay_ms(180);   // ~120-180 ms for first measurement
}

// ─── Read Lux ─────────────────────────────────────────────────────────────
uint16_t BH1750_readLux(void)
{
    uint8_t  msb, lsb;
    uint16_t raw;

    i2c_waitForReady();
    i2c_sendStart();
    i2c_sendAddrForRead(BH1750_ADDR);

    msb = i2c_readData(1);   // read MSB — send ACK
    lsb = i2c_readData(0);   // read LSB — send NACK (last byte)

    i2c_sendStop();

    raw = ((uint16_t)msb << 8) | lsb;

    // BH1750 formula: lux = raw / 1.2
    return (uint16_t)(raw / 1.2f);
}