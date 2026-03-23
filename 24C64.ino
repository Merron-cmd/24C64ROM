#define SCL A4
#define SDA A5

#include "I2C.h"

//4 MSBs of 24C64 address is 1010b 
#define ADDR_24C64_WRITE 0xA0
#define ADDR_24C64_READ 0xA1

/*
==========24C64 FUNCTIONS==========
*/

void writeByte(unsigned char id, unsigned char dat, unsigned int addr);
void writePage(unsigned char id, unsigned char* arr, unsigned int addr, unsigned char length);
void writePageRoll(unsigned char id, unsigned char* arr, unsigned int addr, unsigned char length);
unsigned char readCurrentByte(unsigned char id);
unsigned char readByte(unsigned char id, unsigned int addr);
void readCurrentSequential(unsigned char id, unsigned char* arr, unsigned int length);
void readRandomSequential(unsigned char id, unsigned char* arr, unsigned int addr, unsigned int length);

void setup()
{
  pinMode(SCL, OUTPUT);
  Serial.begin(9600);
  while(!Serial);
  /*unsigned char arr[48] = "I love you";
  unsigned char arr2[48] = {2, 4, 6, 8, 10, 12, 14, 16, 18, 20};
  writePage(1, arr, 0x0000, 32);
  writePage(0, arr2, 0x0000, 32);*/
  unsigned char arr2[48] = "";
  readRandomSequential(1, arr2, 0x0000, 10);
  Serial.println((char*)arr2);
  /*for(int i = 0; i < 32; i ++)
    Serial.println(arr[i]);*/
}

void loop()
{

}

/*
Caution: the maximum for continuous writing is 32, and the same row only(b12~b5 are the same).
This function will correct the length, if it overflows this page.
For rolling over when overflowing, try writePageRoll().
*/
void writePage(unsigned char id, unsigned char* arr, unsigned int addr, unsigned char length)
{
  IIC_start();
  IIC_sendByte(ADDR_24C64_WRITE | (id << 1));
  if(IIC_waitACK())
  {
    Serial.println("ACK time out!");
    IIC_stop();
    return;
  }
  IIC_sendByte(addr / 256);
  if(IIC_waitACK())
  {
    Serial.println("ACK time out!");
    IIC_stop();
    return;
  }
  IIC_sendByte(addr % 256);
  if(IIC_waitACK())
  {
    Serial.println("ACK time out!");
    IIC_stop();
    return;
  }
  length = min((addr | 0x001F) - addr + 1, length);
  for(int i = 0; i < length; i ++)
  {
    IIC_sendByte(arr[i]);
    if(IIC_waitACK())
    {
      Serial.println("ACK time out!");
      IIC_stop();
      return;
    }
  }
  IIC_stop();
  do
  {
    IIC_start();
    IIC_sendByte(ADDR_24C64_WRITE);

  }while(IIC_waitACK());
}

void writePageRoll(unsigned char id, unsigned char* arr, unsigned int addr, unsigned char length)
{
  IIC_start();
  IIC_sendByte(ADDR_24C64_WRITE | (id << 1));
  if(IIC_waitACK())
  {
    Serial.println("ACK time out!");
    IIC_stop();
    return;
  }
  IIC_sendByte(addr / 256);
  if(IIC_waitACK())
  {
    Serial.println("ACK time out!");
    IIC_stop();
    return;
  }
  IIC_sendByte(addr % 256);
  if(IIC_waitACK())
  {
    Serial.println("ACK time out!");
    IIC_stop();
    return;
  }
  for(int i = 0; i < length; i ++)
  {
    IIC_sendByte(arr[i]);
    if(IIC_waitACK())
    {
      Serial.println("ACK time out!");
      IIC_stop();
      return;
    }
  }
  IIC_stop();
  do
  {
    IIC_start();
    IIC_sendByte(ADDR_24C64_WRITE);

  }while(IIC_waitACK());
}

void writeByte(unsigned char id, unsigned char dat, unsigned int addr)
{
  IIC_start();
  IIC_sendByte(ADDR_24C64_WRITE | (id << 1));
  if(IIC_waitACK())
  {
    Serial.println("ACK time out!");
    IIC_stop();
    return;
  }
  IIC_sendByte(addr / 256);
  if(IIC_waitACK())
  {
    Serial.println("ACK time out!");
    IIC_stop();
    return;
  }
  IIC_sendByte(addr % 256);
  if(IIC_waitACK())
  {
    Serial.println("ACK time out!");
    IIC_stop();
    return;
  }
  IIC_sendByte(dat);
  if(IIC_waitACK())
  {
    Serial.println("ACK time out!");
    IIC_stop();
    return;
  }
  IIC_stop();
  do
  {
    IIC_start();
    IIC_sendByte(ADDR_24C64_WRITE);

  }while(IIC_waitACK());
}

unsigned char readCurrentByte(unsigned char id)
{
  unsigned char dat = 0;
  IIC_start();
  IIC_sendByte(ADDR_24C64_READ | (id << 1));
  if(IIC_waitACK())
  {
    Serial.println("ACK time out!");
    IIC_stop();
    return 0xFF;
  }
  pinMode(SDA, INPUT);
  for(int i = 0; i < 8; i ++)
  {
    digitalWrite(SCL, HIGH);
    IIC_delay(1);
    dat = (dat << 1) + digitalRead(SDA);
    digitalWrite(SCL, LOW);
    IIC_delay(1);
  }
  IIC_NACK();
  IIC_stop();
  return dat;
}

unsigned char readByte(unsigned char id, unsigned int addr)
{
  IIC_start();
  IIC_sendByte(ADDR_24C64_WRITE | id << 1);
  if(IIC_waitACK())
  {
    Serial.println("ACK time out!");
    IIC_stop();
    return 0xFF;
  }
  IIC_sendByte(addr / 256);
  if(IIC_waitACK())
  {
    Serial.println("ACK time out!");
    IIC_stop();
    return 0xFF;
  }
  IIC_sendByte(addr % 256);
  if(IIC_waitACK())
  {
    Serial.println("ACK time out!");
    IIC_stop();
    return 0xFF;
  }
  return readCurrentByte(id);
}

void readCurrentSequential(unsigned char id, unsigned char* arr, unsigned int length)
{
  unsigned char dat = 0;
  IIC_start();
  IIC_sendByte(ADDR_24C64_READ | (id << 1));
  if(IIC_waitACK())
  {
    Serial.println("ACK time out!");
    IIC_stop();
    return 0xFF;
  }
  for(int j = 0; j < length; j ++)
  {
    dat = 0;
    pinMode(SDA, INPUT);
    for(int i = 0; i < 8; i ++)
    {
      digitalWrite(SCL, HIGH);
      IIC_delay(1);
      dat = (dat << 1) + digitalRead(SDA);
      digitalWrite(SCL, LOW);
      IIC_delay(1);
    }
    arr[j] = dat;
    if(j < length - 1)
      IIC_ACK();
  }
  IIC_NACK();
  IIC_stop();
}

void readRandomSequential(unsigned char id, unsigned char* arr, unsigned int addr, unsigned int length)
{
  IIC_start();
  IIC_sendByte(ADDR_24C64_WRITE | (id << 1));
  if(IIC_waitACK())
  {
    Serial.println("ACK time out!");
    IIC_stop();
    return 0xFF;
  }
  IIC_sendByte(addr / 256);
  if(IIC_waitACK())
  {
    Serial.println("ACK time out!");
    IIC_stop();
    return 0xFF;
  }
  IIC_sendByte(addr % 256);
  if(IIC_waitACK())
  {
    Serial.println("ACK time out!");
    IIC_stop();
    return 0xFF;
  }
  readCurrentSequential(id, arr, length);
}