#ifndef __BOARD_FACTORY_H__
#define __BOARD_FACTORY_H__

class Board;

namespace BoardFactory
{
  // Returns a reference to the singleton Board for this binary.
  // Concrete type is selected at compile time via SEEDSTUDIO_TRMNL.
  Board& instance();
}

#endif // __BOARD_FACTORY_H__
