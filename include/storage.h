#ifndef STORAGE_H
#define STORAGE_H

#include "parking.h"
#include <stdbool.h>

#define STORAGE_FILE "parking.dat"

bool saveParkingData(const char *path, const VehicleArray *vehicles,
                     const TicketArray *tickets);
bool loadParkingData(const char *path, VehicleArray *vehicles,
                     TicketArray *tickets);

#endif
