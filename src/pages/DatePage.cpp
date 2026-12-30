#include <stdio.h>
#include "pages/DatePage.hpp"
#include "pages/TextHelper.hpp"

void DatePage::text(const tm &now, char *out, size_t size) {
  snprintf(out, size, "%s der %d. %s", getDayOfTheWeek(now.tm_wday), now.tm_mday, getMonthOfTheYear(now.tm_mon));
}
