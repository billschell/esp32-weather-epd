#ifndef __FIREBEETLE_BOARD_H__
#define __FIREBEETLE_BOARD_H__

#include "Board.h"

class FirebeetleBoard : public Board
{
public:
  FirebeetleBoard();

  void prepareForUpload() override;
  void powerOnDisplay() override;
  void powerOffDisplay() override;
  uint32_t readBatteryVoltage() override;
  bool hasIndoorSensor() const override { return true; }
};

#endif // __FIREBEETLE_BOARD_H__
