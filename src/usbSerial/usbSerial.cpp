#ifndef USB_SERIAL_CPP
#define USB_SERIAL_CPP

#include "usbSerial.h"

#include <stdlib.h>
#include <stdint.h>
#include <sys/stat.h>   //chmod,open
#include <termios.h>    //ターミナルI/O用Unix API
#include <unistd.h>     //read, write, close
#include <sys/types.h>  //open
#include <fcntl.h>      //open
#include <linux/serial.h>
#include <sys/ioctl.h>

#include <time.h>



static speed_t getBaudrateFlag(uint32_t baudrate);

USBSerial::USBSerial(char* _device_name, const uint32_t baudrate, float timeout): _device_name_(_device_name), baudrate_(baudrate), timeout_(timeout){
  fd_ = open(_device_name_, (O_RDWR | O_NOCTTY | O_NONBLOCK));
  fcntl(fd_, F_SETFL, 0);


  //設定のロード
  struct termios conf_tio;
  tcgetattr(fd_, &conf_tio);

  //baudrateの設定
  cfsetspeed(&conf_tio, getBaudrateFlag(baudrate_));
  conf_tio.c_lflag &= ~(ECHO | ICANON);
  cfmakeraw(&conf_tio);

  conf_tio.c_cc[VMIN]  = 0;
  conf_tio.c_cc[VTIME] = 0;

  tcsetattr(fd_, TCSANOW, &conf_tio);

  struct serial_struct serial_setting;
  ioctl(fd_, TIOCGSERIAL, &serial_setting);
  serial_setting.flags |= ASYNC_LOW_LATENCY;
  ioctl(fd_, TIOCSSERIAL, &serial_setting);
}

USBSerial::~USBSerial(){
  close(fd_);
}

void USBSerial::transmitBytes(void* _buf, uint32_t transmit_byte_size){
  write(fd_, _buf, transmit_byte_size);
}

bool USBSerial::receiveBytes(void* _buf, uint32_t read_byte_size){
  uint32_t start_time = clock();

  while(((clock() - start_time)/CLOCKS_PER_SEC) < timeout_){
    if(getAvailableByte() >= read_byte_size){
      read(fd_, _buf, read_byte_size);
      return true;
    }
  }
  return false;
}


void USBSerial::clearBuf(){
  while(getAvailableByte() != 0){
    uint8_t buf = 0;
    receiveBytes(&buf, 1);
  }
}

int USBSerial::getAvailableByte(){
  int available_size = 0;
  ioctl(fd_, FIONREAD, &available_size);
  return available_size;
}

static speed_t getBaudrateFlag(uint32_t baudrate){
    switch(baudrate){
    case 9600:
      return B9600;
    case 19200:
      return B19200;
    case 38400:
      return B38400;
    case 57600:
      return B57600;
    case 115200:
      return B115200;
    case 230400:
      return B230400;
    case 460800:
      return B460800;
    case 500000:
      return B500000;
    case 576000:
      return B576000;
    case 921600:
      return B921600;
    case 1000000:
      return B1000000;
    case 1152000:
      return B1152000;
    case 1500000:
      return B1500000;
    case 2000000:
      return B2000000;
    case 2500000:
      return B2500000;
    case 3000000:
      return B3000000;
    case 3500000:
      return B3500000;
    case 4000000:
      return B4000000;
    default:
      return -1;
  }
}


#endif //USB_SERIAL_CPP