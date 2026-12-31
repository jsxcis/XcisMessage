#include "Arduino.h"
#include "XcisMessage.h"
#include <stdio.h>
#include <string.h>


Print *XcisMessage::output = &Serial;

XcisMessage::XcisMessage()
{
  // Constructor
  
  //Serial.println("XcisMessage::Constructor");
   for (int i = 0; i < sizeof(this->payload); i++ )
    {
        this->payload[i] = 0;
    }

}
void XcisMessage::resetPayload()
{
   for (int i = 0; i < sizeof(this->payload); i++ )
    {
        this->payload[i] = 0;
    }
}
void XcisMessage::sayHello()
{
  output->println("Hello from XcisMessage");
  this->message.sayHello();
  this->message.displayMessage();
  /*
  message.setLocationID(0x01); // 8 bit value corresponding to a farm ID. 
  message.setSensorType(TANK); // 8 bit value correspinding to a sensor type
  message.setCommand(SENSOR_DATA_REQUEST); // 8 bit value corresponding to a command
  //JONATHAN EDGAR SHARP 030367A
  // 4a 4f 4e 41 54 48 41 4e 20 45 44 47 41 52 20 53 48 41 52 50 20 30 33 30 33 36 37 41
  uint8_t payload[28] = {0x4a, 0x4f, 0x4e, 0x41, 0x54, 0x48, 0x41, 0x4e, 0x20, 0x45, 0x44, 0x47, 0x41, 0x52, 0x20, 0x53, 0x48, 0x41, 0x52, 0x50, 0x20, 0x30, 0x33, 0x30, 0x33, 0x36, 0x37, 0x41};
  message.setPayload(payload,sizeof(payload));
  message.setCrc(0x45);
  message.displayMessage();
  */
  return;
}
void XcisMessage::createStatusPayload(uint8_t command,uint32_t uid, uint8_t deviceType)
{
  //Serial.print("XcisMessage::createStatusPayload");
  sensor_status sts;
  if (command == STATUS_RESPONSE)
  {
    sts.uid = __builtin_bswap32(uid); // Make sure we use byte order swap for 16 and 32 bit values
    sts.deviceType = deviceType;
    // now convert to an array
    this->resetPayload();
    used = 0;
    memmove(&payload[used], &sts.uid, sizeof(sts.uid));
    used += sizeof(sts.uid);
    memmove(&payload[used], &sts.deviceType, sizeof(sts.deviceType));
    used += sizeof(sts.deviceType);
    //Serial.print("Payload used:");
    //Serial.println(used);
  }
  else
  {
    output->println("Command not found - sending ZEROs");
  }
}
void XcisMessage::createWindSensorPayload(uint8_t command, uint16_t battery, uint16_t windSpeed, uint16_t windCalDirection, uint16_t windCompassDirection)
{
  //Serial.print("XcisMessage::createWindSensorPayload");
  wind_Sensor sensor;
  if (command == SENSOR_DATA_RESPONSE)
  {
    sensor.battery = __builtin_bswap16(battery); // Make sure we use byte order swap for 16 and 32 bit values
    sensor.windSpeed = __builtin_bswap16(windSpeed);
    sensor.windCalDirection = __builtin_bswap16(windCalDirection);
    sensor.windCompassDirection = __builtin_bswap16(windCompassDirection);
    // now convert to an array
    this->resetPayload();
    used = 0;
    memmove(&payload[used], &sensor.battery, sizeof(sensor.battery));
    used += sizeof(sensor.battery);
    memmove(&payload[used], &sensor.windSpeed, sizeof(sensor.windSpeed));
    used += sizeof(sensor.windSpeed);
    memmove(&payload[used], &sensor.windCalDirection, sizeof(sensor.windCalDirection));
    used += sizeof(sensor.windCalDirection);
    memmove(&payload[used], &sensor.windCompassDirection, sizeof(sensor.windCompassDirection));
    used += sizeof(sensor.windCompassDirection);
    //Serial.print("Payload used:");
    //Serial.println(used);
  }
  else
  {
    output->println("Command not found - sending ZEROs");
  }
}
void XcisMessage::createPulseCounterPayload(uint8_t command,uint16_t battery, uint16_t value, uint32_t accumulatedDataToken )
{
  //Serial.print("XcisMessage::createPulseCounterPayload");
  pulse_counter pcm;
  if (command == SENSOR_DATA_RESPONSE)
  {
    pcm.battery = __builtin_bswap16(battery); // Make sure we use byte order swap for 16 and 32 bit values
    pcm.value = __builtin_bswap16(value);
    pcm.accumulatedDataToken =  __builtin_bswap32(accumulatedDataToken);
    // now convert to an array
    this->resetPayload();
    used = 0;
    memmove(&payload[used], &pcm.battery, sizeof(pcm.battery));
    used += sizeof(pcm.battery);
    memmove(&payload[used], &pcm.value, sizeof(pcm.value));
    used += sizeof(pcm.value);
    memmove(&payload[used], &pcm.accumulatedDataToken, sizeof(pcm.accumulatedDataToken));
    used += sizeof(pcm.accumulatedDataToken);
    //Serial.print("Payload used:");
    //Serial.println(used);
  }
  else
  {
    output->println("Command not found - sending ZEROs");
  }
}
void XcisMessage::createDistancePayload(uint8_t command,uint16_t battery, uint16_t value)
{
  //Serial.print("XcisMessage::createDistancePayload");
  distance dist;
  if (command == SENSOR_DATA_RESPONSE)
  {
    dist.battery = __builtin_bswap16(battery); // Make sure we use byte order swap for 16 and 32 bit values
    dist.value = __builtin_bswap16(value);
    // now convert to an array
    this->resetPayload();
    used = 0;
    memmove(&payload[used], &dist.battery, sizeof(dist.battery));
    used += sizeof(dist.battery);
    memmove(&payload[used], &dist.value, sizeof(dist.value));
    used += sizeof(dist.value);
    //Serial.print("Payload used:");
    //Serial.println(used);
  }
  else
  {
    output->println("Command not found - sending ZEROs");
  }
}
/*void XcisMessage::createVoltagePayload(uint8_t command,uint16_t battery, uint16_t value)
{
  //Serial.print("XcisMessage::createVoltagePayload");
  voltage volts;
  if (command == SENSOR_DATA_RESPONSE)
  {
    volts.battery = __builtin_bswap16(battery); // Make sure we use byte order swap for 16 and 32 bit values
    volts.value = __builtin_bswap16(value);
    // now convert to an array
    this->resetPayload();
    used = 0;
    memmove(&payload[used], &volts.battery, sizeof(volts.battery));
    used += sizeof(volts.battery);
    memmove(&payload[used], &volts.value, sizeof(volts.value));
    used += sizeof(volts.value);
    //Serial.print("Payload used:");
    //Serial.println(used);
  }
  else
  {
    output->println("Command not found - sending ZEROs");
  }
}
*/
void XcisMessage::createVoltagePayload(uint8_t command,uint16_t battery, uint16_t pos_fenceVoltage, uint16_t neg_fenceVoltage)
{
  //Serial.print("XcisMessage::createVoltagePayload");
  voltage volts;
  if (command == SENSOR_DATA_RESPONSE)
  {
    volts.battery = __builtin_bswap16(battery); // Make sure we use byte order swap for 16 and 32 bit values
    volts.pos_fenceVoltage = __builtin_bswap16(pos_fenceVoltage);
    volts.neg_fenceVoltage = __builtin_bswap16(neg_fenceVoltage);
    // now convert to an array
    this->resetPayload();
    used = 0;
    memmove(&payload[used], &volts.battery, sizeof(volts.battery));
    used += sizeof(volts.battery);
    
    memmove(&payload[used], &volts.pos_fenceVoltage, sizeof(volts.pos_fenceVoltage));
    used += sizeof(volts.pos_fenceVoltage);

    memmove(&payload[used], &volts.neg_fenceVoltage, sizeof(volts.neg_fenceVoltage));
    used += sizeof(volts.neg_fenceVoltage);
    //Serial.print("Payload used:");
    //Serial.println(used);
  }
  else
  {
    output->println("Command not found - sending ZEROs");
  }
}
void XcisMessage::createBorePayload( uint8_t command, uint16_t battery, uint16_t currentValue, uint8_t boreState)
{
  //Serial.print("XcisMessage::createBorePayload");
  boreStatus status;
  if (command == SENSOR_DATA_RESPONSE)
  {
    status.battery = __builtin_bswap16(battery); // Make sure we use byte order swap for 16 and 32 bit values
    status.currentValue = __builtin_bswap16(currentValue);
    //status.accumulatedPulses = __builtin_bswap16(accumulatedPulses);
    //status.accumulatedDataToken = __builtin_bswap32(accumulatedDataToken);
    status.boreState = boreState;
    // now convert to an array
    this->resetPayload();
    used = 0;
    memmove(&payload[used], &status.battery, sizeof(status.battery));
    used += sizeof(status.battery);
    memmove(&payload[used], &status.currentValue, sizeof(status.currentValue));
    used += sizeof(status.currentValue);
    //memmove(&payload[used], &status.accumulatedPulses, sizeof(status.accumulatedPulses));
    //used += sizeof(status.accumulatedPulses);
    //memmove(&payload[used], &status.accumulatedDataToken, sizeof(status.accumulatedDataToken));
    //used += sizeof(status.accumulatedDataToken);
    memmove(&payload[used], &status.boreState, sizeof(status.boreState));
    used += sizeof(status.boreState);
    //Serial.print("Payload used:");
    //Serial.println(used);
  }
  else
  {
    output->println("Command not found - sending ZEROs");
  }

}
void XcisMessage::createWeatherPayload( uint8_t command, uint16_t battery, uint16_t temperature, uint16_t humidity, uint16_t pressure, uint16_t altitude)
{
  //Serial.print("XcisMessage::createWeatherPayload");
  weather_data weather;
  if (command == SENSOR_DATA_RESPONSE)
  {
    weather.battery = __builtin_bswap16(battery); // Make sure we use byte order swap for 16 and 32 bit values
    weather.temperature = __builtin_bswap16(temperature);
    weather.humidity = __builtin_bswap16(humidity);
    weather.pressure = __builtin_bswap16(pressure);
    weather.altitude = __builtin_bswap16(altitude);
    // now convert to an array
    this->resetPayload();
    used = 0;
    memmove(&payload[used], &weather.battery, sizeof(weather.battery));
    used += sizeof(weather.battery);
    memmove(&payload[used], &weather.temperature, sizeof(weather.temperature));
    used += sizeof(weather.temperature);
    memmove(&payload[used], &weather.humidity, sizeof(weather.humidity));
    used += sizeof(weather.humidity);
    memmove(&payload[used], &weather.pressure, sizeof(weather.pressure));
    used += sizeof(weather.pressure);
    memmove(&payload[used], &weather.altitude, sizeof(weather.altitude));
    used += sizeof(weather.altitude);
    
    //Serial.print("Payload used:");
    //Serial.println(used);
  }
  else
  {
    output->println("Command not found - sending ZEROs");
  }
}
void XcisMessage::addSolarVoltage(uint16_t hundredths)
{
  payload[SOLAR_OFFSET] = SOLAR_MARKER;
  payload[SOLAR_OFFSET + 1] = hundredths >> 8;
  payload[SOLAR_OFFSET + 2] = hundredths & 0xFF;
}
bool XcisMessage::getSolarVoltage(uint16_t &hundredths)
{
  if (payload[SOLAR_OFFSET] != SOLAR_MARKER)
  {
    return false;
  }
  hundredths = ((uint16_t)payload[SOLAR_OFFSET + 1] << 8) | payload[SOLAR_OFFSET + 2];
  return true;
}
void XcisMessage::processPulseCounterPayload(pulse_counter &pcm)
 {
       memmove(&pcm,this->payload,sizeof(pulse_counter));
       pcm.battery =  __builtin_bswap16(pcm.battery);
       pcm.value = __builtin_bswap16(pcm.value);
       pcm.accumulatedDataToken = __builtin_bswap32(pcm.accumulatedDataToken);
 }
 void XcisMessage::processDistancePayload(distance &dist)
 {
       memmove(&dist,this->payload,sizeof(distance));
       dist.battery =  __builtin_bswap16(dist.battery);
       dist.value = __builtin_bswap16(dist.value);
 }
 void XcisMessage::processVoltagePayload(voltage &volts)
 {
       memmove(&volts,this->payload,sizeof(voltage));
       volts.battery =  __builtin_bswap16(volts.battery);
       volts.pos_fenceVoltage = __builtin_bswap16(volts.pos_fenceVoltage);
       volts.neg_fenceVoltage = __builtin_bswap16(volts.neg_fenceVoltage);
 }
void XcisMessage::processBorePayload(boreStatus &status)
 {
       memmove(&status,this->payload,sizeof(boreStatus));
       status.battery =  __builtin_bswap16(status.battery);
       status.currentValue = __builtin_bswap16(status.currentValue);
       //status.accumulatedPulses = __builtin_bswap16(status.accumulatedPulses);
       //status.accumulatedDataToken = __builtin_bswap32(status.accumulatedDataToken);
 }
 void XcisMessage::processWeatherPayload(weather_data &weather)
 {
       memmove(&weather,this->payload,sizeof(weather_data));
       weather.battery =  __builtin_bswap16(weather.battery);
       weather.temperature = __builtin_bswap16(weather.temperature);
       weather.humidity = __builtin_bswap16(weather.humidity);
       weather.pressure = __builtin_bswap16(weather.pressure);
       weather.altitude = __builtin_bswap16(weather.altitude);
 }
 void XcisMessage::processWindPayload(wind_Sensor &wind)
 {
       memmove(&wind,this->payload,sizeof(wind_Sensor));
       wind.battery =  __builtin_bswap16(wind.battery);
       wind.windSpeed = __builtin_bswap16(wind.windSpeed);
       wind.windCalDirection = __builtin_bswap16(wind.windCalDirection);
       wind.windCompassDirection = __builtin_bswap16(wind.windCompassDirection);
 }
 void XcisMessage::processStatusPayload(sensor_status &status)
 {
       memmove(&status,this->payload,sizeof(sensor_status));
       status.uid =  __builtin_bswap32(status.uid);
 }
 void XcisMessage::processControlPayload(sensor_control_data &control)
 {
       memmove(&control,this->payload,sizeof(sensor_control_data));
       control.value =  __builtin_bswap16(control.value);
 }
 void XcisMessage::processUpdatePayload(sensor_update_loraID_request &update)
 {
      memmove(&update,this->payload,sizeof(sensor_update_loraID_request));
      update.gatewayID = update.gatewayID;
      update.newLoraID = __builtin_bswap16(update.newLoraID);
      update.deviceUID =  __builtin_bswap16(update.deviceUID);
       
 }
void XcisMessage::createCommandPayload(uint8_t command,uint8_t nodeId)
{
  //Serial.print("XcisMessage::createCommandPayload");
  this->resetPayload();
  
  if (command == SENSOR_DATA_REQUEST)
  {
    sensor_data_request.gatewayID = nodeId;
    // now convert to an array
    used = 0;
    memmove(&payload[used], &sensor_data_request.gatewayID, sizeof(sensor_data_request.gatewayID));
    used += sizeof(sensor_data_request.gatewayID);
  }
  else if (command == STATUS_REQUEST)
  {
    sensor_data_request.gatewayID = nodeId;
    // now convert to an array
    used = 0;
    memmove(&payload[used], &sensor_data_request.gatewayID, sizeof(sensor_data_request.gatewayID));
    used += sizeof(sensor_data_request.gatewayID);
  }
  else if ((command == CONTROL_ON) || (command == CONTROL_OFF))
  {
    //Serial.println("Creating Command Payload");
    sensor_data_request.gatewayID = nodeId;
    // now convert to an array
    used = 0;
    memmove(&payload[used], &sensor_data_request.gatewayID, sizeof(sensor_data_request.gatewayID));
    used += sizeof(sensor_data_request.gatewayID);
    //Serial.println("Done");
  }
  else
  {
    output->println("Command not found - sending ZEROs");
  }
}
void XcisMessage::createCommandPayload(uint8_t command, uint16_t value,  uint8_t nodeId)
{
  //Serial.print("XcisMessage::createCommandPayload");
  this->resetPayload();
  
  if ((command == CONTROL_ON) || (command == CONTROL_OFF))
  {
    //Serial.println("Creating Command Payload");
    sensor_control_request.value = __builtin_bswap16(value);
    sensor_control_request.gatewayID = nodeId;
    // now convert to an array
    used = 0;
    memmove(&payload[used], &sensor_control_request.gatewayID, sizeof(sensor_control_request.gatewayID));
    used += sizeof(sensor_control_request.gatewayID);
    memmove(&payload[used], &sensor_control_request.value, sizeof(sensor_control_request.value));
    used += sizeof(sensor_control_request.value);
    //Serial.println("Done");
  }
  else
  {
    output->println("Command not found - sending ZEROs");
  }
}
void XcisMessage::createUpdatePayload(uint8_t command, uint16_t newLoraID,uint16_t deviceUID, uint8_t nodeId)
{
  //Serial.print("XcisMessage::createCommandPayload");
  this->resetPayload();
  sensor_update_loraID_request request;

  if (command == SET_SENSOR_LORAID)
  {
    //Serial.println("Creating Command Payload");
    request.newLoraID = __builtin_bswap16(newLoraID);
    request.deviceUID = __builtin_bswap16(deviceUID);
    request.gatewayID = nodeId;
    // now convert to an array
    used = 0;
    memmove(&payload[used], &request.gatewayID, sizeof(request.gatewayID));
    used += sizeof(request.gatewayID);

    memmove(&payload[used], &request.newLoraID, sizeof(request.newLoraID));
    used += sizeof(request.newLoraID);

    memmove(&payload[used], &request.deviceUID, sizeof(request.deviceUID));
    used += sizeof(request.deviceUID);

    //Serial.println("Done");
  }
  else
  {
    output->println("Command not found - sending ZEROs");
  }

}
void XcisMessage::createMessage(uint8_t *data, uint8_t locationID, uint8_t deviceType, uint8_t command)
{
  //Serial.println("XcisMessage::createMessage");
  this->message.setLocationID(locationID);
  this->message.setDeviceType(deviceType);
  this->message.setCommand(command);
  // Copy payload into message payload
  //memcpy(this->payload, paydata, sizeof(payload));
  //this->message.setPayload(this->payload,sizeof(this->payload));
  // Can do direct copy provided size is set - ignore internal payload
  this->message.setPayload(this->payload,sizeof(this->payload));
  this->message.setCrc(0x4567);
  
  //uint16_t crc = 0x1234;
  //crc = this->message.ip_checksum(data,sizeof(data));
  //this->message.setCrc(crc);
  // Convert the message structure into a buffer
  this->message.getBuffer(this->buffer);
  // Copy the buffer into the incoming user buffer
  memcpy(data, this->buffer, sizeof(buffer));
}
void XcisMessage::createMessage(uint8_t *data, uint8_t locationID, uint8_t deviceType, uint8_t command, int8_t snr,  int16_t rssi, uint8_t hops)
{
  //Serial.println("XcisMessage::createMessage");
  this->message.setLocationID(locationID);
  this->message.setDeviceType(deviceType);
  this->message.setCommand(command);
  // Copy payload into message payload
  //memcpy(this->payload, paydata, sizeof(payload));
  //this->message.setPayload(this->payload,sizeof(this->payload));
  // Can do direct copy provided size is set - use internal payload set by createPayload by device
  this->message.setPayload(this->payload,sizeof(this->payload));
  this->message.setSnr(snr);
  this->message.setRssi(rssi);
  output->print("Hops:");
  output->println((int)hops);
  this->message.setHops(hops);
  this->message.setHops(hops);
  //this->message.setCrc(0x4567);
  uint16_t crc = 0x1234;
  crc = this->message.ip_checksum(this->payload,sizeof(this->payload));
  this->message.setCrc(crc);
  // Convert the message structure into a buffer
  this->message.getBuffer(this->buffer);
  // Copy the buffer into the incoming user buffer
  memcpy(data, this->buffer, sizeof(buffer));
  this->message.displayMessage();
}
void XcisMessage::createMessage(uint8_t *data, uint8_t locationID, uint8_t deviceType, uint8_t command, uint8_t *paydata)
{
  //Serial.println("XcisMessage::createMessage");
  this->message.setLocationID(locationID);
  this->message.setDeviceType(deviceType);
  this->message.setCommand(command);
  // Copy payload into message payload
  //memcpy(this->payload, paydata, sizeof(payload));
  //this->message.setPayload(this->payload,sizeof(this->payload));
  // Can do direct copy provided size is set - ignore internal payload
  this->message.setPayload(paydata,sizeof(paydata));
  this->message.setCrc(0x4567);
  
  //uint16_t crc = 0x1234;
  //crc = this->message.ip_checksum(data,sizeof(data));
  //this->message.setCrc(crc);
  // Convert the message structure into a buffer
  this->message.getBuffer(this->buffer);
  // Copy the buffer into the incoming user buffer
  memcpy(data, this->buffer, sizeof(buffer));
}
void XcisMessage::createMessage(uint8_t *data, uint8_t locationID, uint8_t deviceType, uint8_t command, uint8_t *paydata, int8_t snr, int16_t rssi, uint8_t hops)
{
  output->println("XcisMessage::createMessage");
  this->message.setLocationID(locationID);
  this->message.setDeviceType(deviceType);
  this->message.setCommand(command);
  // Copy payload into message payload
  //memcpy(this->payload, paydata, sizeof(payload));
  //this->message.setPayload(this->payload,sizeof(this->payload));
  // Can do direct copy provided size is set - ignore internal payload
  this->message.setPayload(paydata,sizeof(paydata));
  this->message.setSnr(snr);
  this->message.setRssi(rssi);
  output->print("Hops:");
  output->println((int)hops);
  this->message.setHops(hops);
  this->message.setCrc(0x4567);
  
  //uint16_t crc = 0x1234;
  //crc = this->message.ip_checksum(data,sizeof(data));
  //this->message.setCrc(crc);
  // Convert the message structure into a buffer
  this->message.getBuffer(this->buffer);
  // Copy the buffer into the incoming user buffer
  memcpy(data, this->buffer, sizeof(buffer));
}

bool XcisMessage::processMessage(uint8_t *data)
{
  //Serial.println("XcisMessage::processMessage");
  this->message.processBuffer(data);
  // check the payload
  this->message.getPayload(this->payload);
  // Payload is stored here - can now process.
  //dumpHex(this->payload,28);
  uint16_t crc = 0;
  crc = this->message.ip_checksum(this->payload,sizeof(this->payload));
  //Serial.print("processMessage CRC check:");
  //Serial.println(crc,HEX);
  uint16_t recv_crc = 1;
  recv_crc = this->message.getCRC();
  //Serial.print("Message CRC:");
  //Serial.println(this->message.getCRC(),HEX);
  if (crc == recv_crc)
  {
    //Serial.println("checksum OK");
    return true;
  }
  else
  {
    output->println("checksum ERR");
    return false;
  }
}

void XcisMessage::dumpHex(void *p, size_t size )
{
  unsigned char *bytes = (unsigned char *)p;
  for ( size_t i = 0 ; i < size ; i++ ) {
    unsigned int b = bytes[i];
    output->print(b,HEX);
  }
  output->println();
}
String XcisMessage::convertDeviceTypeToString(uint8_t deviceType)
{
    String device;
    switch(deviceType)
    {
        case RAIN_GAUGE:
        { 
            device = "RainGauge"; 
            break;
        }
        case FLOW_METER:
        { 
            device = "FlowMeter";
            break;
        }
        case TROUGH:
        {
            device = "Trough";
            break;
        }
        case TANK:
        {
            device = "Tank";
            break;
        }
        case FENCE:
        {
           device = "Fence";
            break;
        }
        case BORE_CONTROLLER:
        {
            device = "Bore";
            break;
        }
        case WEATHER_SENSOR:
        {
            device = "WeatherSensor";
            break;
        }
        case GATEWAY:
        {
            device = "Gateway";
            break;
        }
        default:
            device = "NULL";
    }
    return device;
}