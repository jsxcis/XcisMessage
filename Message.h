#ifndef Message_h
#define Message_h

#include "Arduino.h"
    // Gateway payload
    struct{
        uint8_t gatewayID;
    } sensor_data_request;

    // Sensor status payload 
    typedef struct{
        uint32_t uid;
        uint8_t  deviceType;
    } sensor_status;

    // WindSensor payload
    typedef struct{
        uint16_t battery;
        uint16_t windSpeed; // in 0.01 km/h
        uint16_t windCalDirection; // in degrees
        uint16_t windCompassDirection; // two letters, first in the high byte: NE = 0x4E45, N = 0x4E00
       
    } wind_Sensor;

    // Pulse counter payload for flow meter or rain gauge
    typedef struct{
        uint16_t battery;
        uint16_t value;
        uint32_t accumulatedDataToken;
    } pulse_counter;

    // Distance Payload for tank or trough
    typedef struct{
        uint16_t battery;
        uint16_t value;
    } distance;

    // Voltage Payload for electric fence
    typedef struct{
        uint16_t battery;
        uint16_t pos_fenceVoltage;
        uint16_t neg_fenceVoltage;
    } voltage;
    // Weather payload
    typedef struct{
        uint16_t battery;
        int16_t temperature;  // in 0.01 degrees Celsius, negative below freezing
        uint16_t humidity;    // in 0.01 percent, WEATHER_NO_READING if the sensor gave no reading
        uint16_t pressure;    // in hPa
        uint16_t altitude;    // in metres, estimated from the pressure
    } weather_data;

    //  Payload for bore controller
    typedef struct{
        uint16_t battery;
        uint16_t currentValue;
        //uint16_t accumulatedPulses; removed as not used
        //uint32_t accumulatedDataToken;    removed as not used
        uint8_t boreState;
    } boreStatus;
    // Payload for bore controller relays
    struct{
        uint8_t gatewayID;
        uint16_t value;
    } sensor_control_request;
     // Payload for bore controller relay
    typedef struct{
        uint8_t gatewayID;
        uint16_t value;
    } sensor_control_data;

    typedef struct{
        uint8_t gatewayID;
        uint16_t newLoraID;
        uint16_t deviceUID;
    } sensor_update_loraID_request;
  

struct Message
{
    public:
    Message();
    void sayHello();
    void displayMessage();
    void dumpHex(void *p, size_t size);
    static Print *output; // where messages are printed, set by XcisMessage::setOutput()
    
    // Base Message contents
    struct __attribute__((packed))
    {
        uint8_t locationID;
        uint8_t deviceType;
        uint8_t command;
        uint8_t payload[23];
        uint8_t hops;         // Number of hops the message has taken
        int8_t   snr;          // SNR in 0.25 dB steps (raw LoRa value)
        int16_t  rssi;         // RSSI in dBm
        uint16_t crc;
    } mess;


    size_t used;
    
      inline void setLocationID(uint8_t nNewValue) {
          this -> mess.locationID = nNewValue;}

      inline uint8_t getLocationID(){return this->mess.locationID;}

      inline void setDeviceType(uint8_t nNewValue) {
          this -> mess.deviceType = nNewValue;}

      inline uint8_t getDeviceType(){return this->mess.deviceType;}

      inline void setCommand(uint8_t nNewValue) {
          this -> mess.command = nNewValue;}

      inline uint8_t getCommand(){return this->mess.command;}

      inline void setSnr(int8_t nNewValue) {
          this -> mess.snr = nNewValue;}
    
        inline int8_t getSnr(){return this->mess.snr;}

      inline void setRssi(int16_t nNewValue) {
          this -> mess.rssi = nNewValue;}

      inline int16_t getRssi(){return this->mess.rssi;}

      inline void setHops(uint8_t nNewValue) {
          this -> mess.hops = nNewValue;}
        inline uint8_t getHops(){return this->mess.hops;}

      inline void setCrc(uint16_t nNewValue) {
          this -> mess.crc = nNewValue;}

      inline uint16_t getCRC(){return this->mess.crc;}

      void setPayload(uint8_t *data,  size_t size );

      void getPayload(uint8_t *data);

      void getBuffer(uint8_t *buffer);
      void processBuffer(uint8_t *buffer);

      uint16_t ip_checksum(void* vdata,size_t length);

};
#endif