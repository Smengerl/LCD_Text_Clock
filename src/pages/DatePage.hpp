#pragma once
#include "pages/Page.hpp"

/** Day of the week and date in words */
class DatePage : public Page {
  public:
    void text(const tm &now, char *out, size_t size) override;
};
