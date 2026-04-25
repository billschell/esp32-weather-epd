#include "BoardFactory.h"

// The only place SEEDSTUDIO_TRMNL appears outside main.cpp's BME280 guard.
// Phase 4 will add an analogous IndoorSensor factory that absorbs the last
// remaining #if.
#ifdef SEEDSTUDIO_TRMNL
  #include "XiaoS3Board.h"
#else
  #include "FirebeetleBoard.h"
#endif

Board& BoardFactory::instance()
{
#ifdef SEEDSTUDIO_TRMNL
  static XiaoS3Board board;
#else
  static FirebeetleBoard board;
#endif
  return board;
}
