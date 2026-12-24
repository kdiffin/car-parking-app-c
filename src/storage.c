#include "../include/storage.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool writeVehicle(FILE *f, const Vehicle *v) {
  if (fwrite(&v->license_plate, sizeof(License), 1, f) != 1 ||
      fwrite(&v->brand, sizeof(Brand), 1, f) != 1 ||
      fwrite(&v->engine, sizeof(Engine), 1, f) != 1 ||
      fwrite(&v->type, sizeof(Type), 1, f) != 1 ||
      fwrite(&v->wheels, sizeof(int), 1, f) != 1 ||
      fwrite(&v->oil_price.representation, sizeof(Representation), 1, f) != 1) {
    return false;
  }

  if (v->oil_price.representation == STRING) {
    int len = v->oil_price.as.string ? (int)strlen(v->oil_price.as.string) : 0;
    if (fwrite(&len, sizeof(int), 1, f) != 1) {
      return false;
    }
    if (len > 0 &&
        fwrite(v->oil_price.as.string, 1, (size_t)len, f) != (size_t)len) {
      return false;
    }
  } else {
    if (fwrite(&v->oil_price.as.number, sizeof(int), 1, f) != 1) {
      return false;
    }
  }

  return true;
}

bool readVehicle(FILE *f, Vehicle *v) {
  if (fread(&v->license_plate, sizeof(License), 1, f) != 1 ||
      fread(&v->brand, sizeof(Brand), 1, f) != 1 ||
      fread(&v->engine, sizeof(Engine), 1, f) != 1 ||
      fread(&v->type, sizeof(Type), 1, f) != 1 ||
      fread(&v->wheels, sizeof(int), 1, f) != 1 ||
      fread(&v->oil_price.representation, sizeof(Representation), 1, f) != 1) {
    return false;
  }

  if (v->oil_price.representation == STRING) {
    int len = 0;
    if (fread(&len, sizeof(int), 1, f) != 1 || len < 0) {
      return false;
    }
    char *str = malloc((size_t)len + 1);
    if (!str) {
      return false;
    }
    if (len > 0 && fread(str, 1, (size_t)len, f) != (size_t)len) {
      free(str);
      return false;
    }
    str[len] = '\0';
    v->oil_price.as.string = str;
  } else {
    if (fread(&v->oil_price.as.number, sizeof(int), 1, f) != 1) {
      return false;
    }
  }

  return true;
}

bool saveParkingData(const char *path, const VehicleArray *vehicles,
                     const TicketArray *tickets) {
  FILE *f = fopen(path, "wb");
  if (!f) {
    return false;
  }

  bool ok = fwrite(&vehicles->count, sizeof(int), 1, f) == 1;
  for (int i = 0; ok && i < vehicles->count; i++) {
    ok = writeVehicle(f, &vehicles->items[i]);
  }

  if (ok) {
    ok = fwrite(&tickets->count, sizeof(int), 1, f) == 1;
  }
  if (ok && tickets->count > 0) {
    ok = fwrite(tickets->items, sizeof(Ticket), (size_t)tickets->count, f) ==
         (size_t)tickets->count;
  }

  if (fclose(f) != 0) {
    ok = false;
  }
  return ok;
}

bool loadParkingData(const char *path, VehicleArray *vehicles,
                     TicketArray *tickets) {
  FILE *f = fopen(path, "rb");
  if (!f) {
    return false;
  }

  int v_count = 0;
  if (fread(&v_count, sizeof(int), 1, f) != 1 || v_count < 0) {
    fclose(f);
    return false;
  }

  VehicleArray loaded_vehicles = vehicleArrayCreate(v_count > 0 ? v_count : 2);
  for (int i = 0; i < v_count; i++) {
    Vehicle v;
    if (!readVehicle(f, &v)) {
      vehicleArrayFree(&loaded_vehicles);
      fclose(f);
      return false;
    }
    vehicleArrayPush(&loaded_vehicles, v);
  }

  int t_count = 0;
  if (fread(&t_count, sizeof(int), 1, f) != 1 || t_count < 0) {
    vehicleArrayFree(&loaded_vehicles);
    fclose(f);
    return false;
  }

  TicketArray loaded_tickets = ticketArrayCreate(t_count > 0 ? t_count : 2);
  for (int i = 0; i < t_count; i++) {
    Ticket t;
    if (fread(&t, sizeof(Ticket), 1, f) != 1) {
      vehicleArrayFree(&loaded_vehicles);
      ticketArrayFree(&loaded_tickets);
      fclose(f);
      return false;
    }
    ticketArrayPush(&loaded_tickets, t);
  }

  fclose(f);
  *vehicles = loaded_vehicles;
  *tickets = loaded_tickets;
  return true;
}
