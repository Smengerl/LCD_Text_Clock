/**
 * What this clock does: its pages and what the buttons do. Change this file to build your own clock.
 */
#include "Setup.hpp"
#include "pages/DatePage.hpp"
#include "pages/TimePage.hpp"

static TimePage timePage;
static DatePage datePage;

// The first page is shown after the start
static Page *const PAGES[] = { &timePage, &datePage };

// Buttons 2 and 3 are free. Examples:
//   { Button::B2, Press::Short, [](App &app) { app.showPage(datePage, { effects::write, 20 }); } },
//   { Button::B3, Press::Long,  [](App &app) { app.showPage(timePage, { effects::matrix, 20 }); } },
static const Binding BINDINGS[] = {
  { Button::B1, Press::Short, [](App &app) { app.nextPage(); } },
  { Button::B4, Press::Short, [](App &app) { app.previousPage(); } },
};

App &setupApp(Display &display) {
  static App app(display, PAGES, sizeof(PAGES) / sizeof(PAGES[0]), BINDINGS, sizeof(BINDINGS) / sizeof(BINDINGS[0]));
  app.begin();
  return app;
}
