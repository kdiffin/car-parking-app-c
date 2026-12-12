#include "../include/parking.h"
#include <stdbool.h>
#include <string.h>

// why cant we just declare arrays with char[3] the way the type name bleeds
// into the variable name is absolutely DISGUSTING!
bool newLicensePlate(char region[4], char numeric[4], License *out) {
  for (int c = 0; c < 4 && numeric[c] != '\0'; c++) {
    if (numeric[c] >= '0' && numeric[c] <= '9') {
      continue;
    } else {
      return false;
    }
  }

  for (int c = 0; c < 4 && region[c] != '\0'; c++) {
    // ascii table for numeric
    if (region[c] >= 'A' && region[c] <= 'z') {
      continue;
    } else {
      return false;
    }
  }

  strcpy(out->region, region);
  strcpy(out->numeric, numeric);

  return true;
}

const char *getBrandName(Brand b) {
  static const char *const brands[] = {
      [ZIG_SOFTWARE_FOUNDATION] = "ZIG SOFTWARE FOUNDATION",
      [GNU] = "GNU",
      [SEALLANG] = "SEALLANG",
      [RUST_FOUNDATION] = "RUST FOUNDATION",
      [IANA] = "IANA",
      [ICANN] = "ICANN",
      [BELL_LABS] = "BELL_LABS",
      [BUNIX] = "BUNIX",
      [PLAN9] = "PLAN9",
      [HTMX] = "HTMX",
      [DOCKER] = "DOCKER",
      [K8S] = "K8S",
      [LINUX_FOUNDATION] = "LINUX_FOUNDATION",
      [CNCF] = "CNCF",
  };

  if (b < 0 || b > CNCF) {
    return "UNKNOWN";
  }
  return brands[b];
}

const char *licenseFull(License l) {
  char str[7]; // 3 + 3 + \0
  strcat(str, l.numeric);
  strcat(str, l.region);
  return str;
}

const char *getTypeName(Type t) {
  static const char *const types[] = {
      [SHELL] = "SHELL",
      [INTERPRETER] = "INTERPRETER",
      [COMPILER] = "COMPILER",
      [CACHE] = "CACHE",
      [QUEUE] = "QUEUE",
      [COMMITLOG] = "COMMITLOG",
      [SERVICE_MESH] = "SERVICE_MESH",
      [CONTROL_PLANE] = "CONTROL_PLANE",
      [DATA_PLANE] = "DATA_PLANE",
      [MMU] = "MMU",
      [OS] = "OS",
      [CONTAINER] = "CONTAINER",
      [PIPELINE] = "PIPELINE",
  };

  if (t < 0 || t > PIPELINE) {
    return "UNKNOWN";
  }
  return types[t];
}

const char *getEngineName(Engine e) {
  static const char *const engines[] = {
      [GCC] = "GCC",
      [GC] = "GC",
      [V8] = "V8",
      [KERNEL] = "KERNEL",
  };

  if (e < 0 || e > KERNEL) {
    return "UNKNOWN";
  }
  return engines[e];
}

bool getTicketFromLicensePlate(License l, Ticket tickets[], int t_count,
                               Ticket *out) {
  for (int i = 0; i < t_count; i++) {
    if (strcmp(tickets[i].vehicle_license.numeric, l.numeric) &&
        strcmp(tickets[i].vehicle_license.region, l.region)) {
      *out = tickets[i];
      return true;
    }
  }

  return false;
}
