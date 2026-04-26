#ifndef __RENDER_WIDGETS_OUTLOOK_GRAPH_H__
#define __RENDER_WIDGETS_OUTLOOK_GRAPH_H__

#include <time.h>
#include "api_response.h"
#include "render/Display.h"

// Hourly temperature + precipitation outlook across the bottom-middle
// of the screen. hourly must point at owm_resp_onecall_t::hourly
// (HOURLY_GRAPH_MAX entries are read).
void drawOutlookGraph(Display& disp, owm_hourly_t *const hourly, tm timeInfo);

#endif // __RENDER_WIDGETS_OUTLOOK_GRAPH_H__
