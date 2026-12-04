// To be included in Client only
// Never include this in the Engine codebase

#ifndef WEAVE_H
#define WEAVE_H

// Needs to be first
#include "weave/entry_point.h"

#include "weave/core/application.h"
#include "weave/core/input.h"
#include "weave/core/key_codes.h"
#include "weave/core/layer.h"
#include "weave/core/log.h"
#include "weave/core/timestep.h"
#include "weave/core/version.h"
#include "weave/core/window.h"

#include "weave/core/events/event.h"
#include "weave/core/events/controller_connect_event.h"
#include "weave/core/events/controller_disconnect_event.h"
#include "weave/core/events/framebuffer_resize_event.h"
#include "weave/core/events/key_press_event.h"
#include "weave/core/events/key_release_event.h"
#include "weave/core/events/mouse_button_press_event.h"
#include "weave/core/events/mouse_button_release_event.h"
#include "weave/core/events/mouse_move_event.h"
#include "weave/core/events/mouse_scroll_event.h"
#include "weave/core/events/window_close_event.h"
#include "weave/core/events/window_resize_event.h"

#include "weave/renderer/renderer.h"
#include "weave/renderer/texture.h"

#endif
