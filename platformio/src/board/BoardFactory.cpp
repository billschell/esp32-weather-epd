#include "BoardFactory.h"

// The only remaining SEEDSTUDIO_TRMNL #ifdef in the codebase. The macro is
// purely a compile-time board-identity flag now -- no other code branches
// on it; everything else dispatches through Board's virtual methods.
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
