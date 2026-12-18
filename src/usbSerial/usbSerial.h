#ifndef USB_SERIAL_H
#define USB_SERIAL_H

#include <stdint.h>

class USBSerial{
    public:
    USBSerial(char* _device_name, const uint32_t baudrate, float timeout);
    ~USBSerial();

    template <typename T>
    void transmit(void* _buf, uint32_t transmit_size);

    void transmitBytes(void* _buf, uint32_t transmit_byte_size);

    template <typename T>
    bool receive(void* _buf, uint32_t read_size);

    bool receiveBytes(void* _buf, uint32_t read_byte_size);

    void clearBuf();

    int getAvailableByte();

    private:
    const char* _device_name_;
    const uint32_t baudrate_;
    int fd_;
    const float timeout_; //[s]
};

template <typename T = uint8_t>
void USBSerial::transmit(void* _buf, uint32_t transmit_size){
  uint32_t transmit_byte_size = transmit_size * sizeof(T);
  transmitBytes(_buf,  transmit_byte_size);
}

template <typename T = uint8_t>
bool USBSerial::receive(void* _buf, uint32_t read_size){
  uint32_t read_byte_size = read_size * sizeof(T);
  return receiveBytes(_buf,  read_byte_size);
}

#endif //USB_SERIAL_H