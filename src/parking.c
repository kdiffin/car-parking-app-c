#include "../include/parking.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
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

// returns the index of the ticket which we matched from the ticket array
int getTicketFromLicensePlate(License l, Ticket tickets[], int t_count) {
  for (int i = 0; i < t_count; i++) {
    if (strcmp(tickets[i].vehicle_license.numeric, l.numeric) == 0 &&
        strcmp(tickets[i].vehicle_license.region, l.region) == 0) {
      return i;
    }
  }

  return -1;
}

int getVehicleFromLicensePlate(License l, Vehicle vehicles[], int v_count) {
  for (int i = 0; i < v_count; i++) {
    if (strcmp(vehicles[i].license_plate.numeric, l.numeric) == 0 &&
        strcmp(vehicles[i].license_plate.region, l.region) == 0) {
      return i;
    }
  }

  return -1;
}

bool equalsIgnoreCase(const char *a, const char *b) {
  while (*a && *b) {
    if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
      return false;
    }
    a++;
    b++;
  }
  return *a == '\0' && *b == '\0';
}

bool parseLicensePlate(const char *plate_str, License *out) {
  if (!plate_str || strlen(plate_str) != 7 || plate_str[3] != '-') {
    return false;
  }
  char region[4];
  char numeric[4];
  memcpy(region, plate_str, 3);
  region[3] = '\0';
  memcpy(numeric, plate_str + 4, 3);
  numeric[3] = '\0';
  return newLicensePlate(region, numeric, out);
}

bool parseBrand(const char *name, Brand *out) {
  for (int i = 0; i < BRAND_COUNT; i++) {
    if (equalsIgnoreCase(name, getBrandName((Brand)i))) {
      *out = (Brand)i;
      return true;
    }
  }
  return false;
}

bool parseEngine(const char *name, Engine *out) {
  for (int i = 0; i < ENGINE_COUNT; i++) {
    if (equalsIgnoreCase(name, getEngineName((Engine)i))) {
      *out = (Engine)i;
      return true;
    }
  }
  return false;
}

bool parseType(const char *name, Type *out) {
  for (int i = 0; i < TYPE_COUNT; i++) {
    if (equalsIgnoreCase(name, getTypeName((Type)i))) {
      *out = (Type)i;
      return true;
    }
  }
  return false;
}

const char *getRandomEvictionPhrase(void) {
  const char *const phrases[] = {
      "You didn't pay your mortgage!",
      "the parking lot has been bought (and so has your car)",
      "You use windows 11",
      "Your car turned into a trasnformer and left.",
  };
  int count = (int)(sizeof(phrases) / sizeof(phrases[0]));
  return phrases[rand() % count];
}

// Books a ticket and parks the vehicle if it does not already have a ticket.
bool bookTicket(VehicleArray *vehicles, TicketArray *tickets, Vehicle v,
                long duration_seconds) {
  if (duration_seconds <= 0) {
    return false;
  }
  if (getTicketFromLicensePlate(v.license_plate, tickets->items,
                                tickets->count) != -1) {
    return false;
  }

  time_t now = time(NULL);
  Ticket t = {
      .start_time = now,
      .end_time = now + duration_seconds,
      .vehicle_license = v.license_plate,
  };

  vehicleArrayPush(vehicles, v);
  ticketArrayPush(tickets, t);
  return true;
}

// Removes a vehicle and its ticket from the lot and returns a random reason.
bool evictVehicle(VehicleArray *vehicles, TicketArray *tickets, License plate,
                  const char **reason_out) {
  int v_idx = getVehicleFromLicensePlate(plate, vehicles->items, vehicles->count);
  int t_idx = getTicketFromLicensePlate(plate, tickets->items, tickets->count);
  if (v_idx == -1 && t_idx == -1) {
    return false;
  }

  if (t_idx != -1) {
    ticketArrayDelete(tickets, t_idx);
  }
  if (v_idx != -1) {
    vehicleArrayDelete(vehicles, v_idx);
  }
  if (reason_out) {
    *reason_out = getRandomEvictionPhrase();
  }
  return true;
}

VehicleArray vehicleArrayCreate(int capacity) {
  VehicleArray arr;
  arr.items = malloc(sizeof(Vehicle) * capacity);
  arr.count = 0;
  arr.capacity = capacity;
  return arr;
}

void vehicleArrayPush(VehicleArray *arr, Vehicle v) {
  if (arr->count == arr->capacity) {
    arr->capacity = arr->capacity == 0 ? 4 : arr->capacity * 2;
    arr->items = realloc(arr->items, sizeof(Vehicle) * arr->capacity);
  }
  arr->items[arr->count] = v;
  arr->count++;
}

bool vehicleArrayDelete(VehicleArray *arr, int index) {
  if (index < 0 || index >= arr->count) {
    return false;
  }

  for (int i = index; i < arr->count - 1; i++) {
    arr->items[i] = arr->items[i + 1];
  }
  arr->count--;
  return true;
}

void vehicleArrayFree(VehicleArray *arr) {
  free(arr->items);
  arr->items = NULL;
  arr->count = 0;
  arr->capacity = 0;
}

TicketArray ticketArrayCreate(int capacity) {
  TicketArray arr;
  arr.items = malloc(sizeof(Ticket) * capacity);
  arr.count = 0;
  arr.capacity = capacity;
  return arr;
}

void ticketArrayPush(TicketArray *arr, Ticket t) {
  if (arr->count == arr->capacity) {
    arr->capacity = arr->capacity == 0 ? 4 : arr->capacity * 2;
    arr->items = realloc(arr->items, sizeof(Ticket) * arr->capacity);
  }
  arr->items[arr->count] = t;
  arr->count++;
}

bool ticketArrayDelete(TicketArray *arr, int index) {
  if (index < 0 || index >= arr->count) {
    return false;
  }

  for (int i = index; i < arr->count - 1; i++) {
    arr->items[i] = arr->items[i + 1];
  }
  arr->count--;
  return true;
}

void ticketArrayFree(TicketArray *arr) {
  free(arr->items);
  arr->items = NULL;
  arr->count = 0;
  arr->capacity = 0;
}
