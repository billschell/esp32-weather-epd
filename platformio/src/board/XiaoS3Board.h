#ifndef __XIAO_S3_BOARD_H__
#define __XIAO_S3_BOARD_H__

#include "Board.h"

class XiaoS3Board : public Board
{
public:
  XiaoS3Board();

  void disableBuiltinLed() override;
  void checkConfigPortal() override;
  void prepareForUpload() override;
  void powerOnDisplay() override;
  void powerOffDisplay() override;
  uint32_t readBatteryVoltage() override;
  IndoorSensor& indoorSensor() override;
};

#endif // __XIAO_S3_BOARD_H__
