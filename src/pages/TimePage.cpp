#include <Arduino.h>
#include "pages/TimePage.hpp"
#include "pages/TextHelper.hpp"

void TimePage::text(const tm &now, char *out, size_t size) {
  switch (now.tm_min) {
    case 0:
    case 1:
    case 2:
      snprintf(out, size, "%s", getHourOfTheDayLong(now.tm_hour));
      break;

    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
      snprintf(out, size, "Fünf nach %s", getHourOfTheDay(now.tm_hour));
      break;

    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
      snprintf(out, size, "Zehn nach %s", getHourOfTheDay(now.tm_hour));
      break;

    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
      snprintf(out, size, "Viertel nach %s", getHourOfTheDay(now.tm_hour));
      break;

    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
      snprintf(out, size, "Zehn vor halb %s", getHourOfTheDay((now.tm_hour + 1) % 24));
      break;

    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
      snprintf(out, size, "Fünf vor halb %s", getHourOfTheDay((now.tm_hour + 1) % 24));
      break;

    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
      snprintf(out, size, "Halb %s", getHourOfTheDay((now.tm_hour + 1) % 24));
      break;

    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
      snprintf(out, size, "Fünf nach halb %s", getHourOfTheDay((now.tm_hour + 1) % 24));
      break;

    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
      snprintf(out, size, "Zehn nach halb %s", getHourOfTheDay((now.tm_hour + 1) % 24));
      break;

    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
      snprintf(out, size, "Viertel vor %s", getHourOfTheDay((now.tm_hour + 1) % 24));
      break;

    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
      snprintf(out, size, "Zehn vor %s", getHourOfTheDay((now.tm_hour + 1) % 24));
      break;

    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
      snprintf(out, size, "Fünf vor %s", getHourOfTheDay((now.tm_hour + 1) % 24));
      break;

    case 58:
    case 59:
      snprintf(out, size, "%s", getHourOfTheDayLong((now.tm_hour + 1) % 24));
      break;

    default:
      log_e("Inplausible time!");
      snprintf(out, size, "FEHLER! Unplausible Uhrzeit");
  }
}
