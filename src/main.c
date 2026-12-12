#include "../include/parking.h"
#include <stdbool.h>
#include <stdio.h>
#include <unistd.h>

#define N 2
#define CAR_ART                                                                \
  "\t\t   ___\n"                                                               \
  "\t\t _/___\\_\n"                                                            \
  "\t\t(o)---(o)"

void drawVehicles(Vehicle vehicles[], Ticket tickets[], int vehicleCount);
void drawParkingSpot(Vehicle vehicle, Ticket tickets[], int spotID);
void welcome(Vehicle v[], Ticket tickets[], int v_count);

int main() {
  License l;
  License l2;
  bool ok = newLicensePlate("XXX", "123", &l);
  bool ok2 = newLicensePlate("YYY", "345", &l2);
  if (!ok || !ok2) {
    printf("bad license plate!");
    return 0;
  }

  Vehicle vehicle_arr[N] = {
      {
          .license_plate = l,
          .brand = GNU,
          .engine = KERNEL,
          .type = OS,
          .oil_price = {.representation = STRING, .as = {.string = "$99"}},
      },
      {
          .license_plate = l,
          .brand = PLAN9,
          .engine = KERNEL,
          .type = OS,
          .oil_price = {.representation = STRING, .as = {.string = "$99"}},
      },
  };

  time_t now = time(NULL);

  Ticket tickets[N] = {
      {
          .start_time = now,
          .end_time = now + 5,
          .vehicle_license = l2,
      },
      {
          .start_time = now,
          .end_time = now + 10,
          .vehicle_license = l2,
      },
  };

  welcome(vehicle_arr, tickets, N);
}

void cleanupParkingLot(Vehicle v[], int v_count) {
  for (int i = 0; i < v_count; i++) {
    // v[i].license_plate
  }
}

void welcome(Vehicle vehicles[], Ticket tickets[], int v_count) {
  puts("welcome to parking!");
  puts("these are the cars inside of here:");
  puts("wait... loading cars...");
  puts("typ: type of vehicle; e: engine; b: brand;");
  sleep(1);
  drawVehicles(vehicles, tickets, v_count);
  while (1) {
    char promptAnswer;
    printf("What now? Book a ticket (T) Check parking lot (C): ");
    // this is the prompt
    scanf(" %c", &promptAnswer);
    switch (promptAnswer) {
    case 'C':
      drawVehicles(vehicles, tickets, v_count);
      break;
    case 'T':
      printf("booking a ticket is unavailable for now\n");
      break;
    default:
      printf("choose from the provided options please.\n");
      break;
    }
  }
}

void drawVehicles(Vehicle v[], Ticket t[], int v_count) {
  printf("%d Vehicles are parked in the parking lot.\n", v_count);
  for (int i = 0; i < v_count; i++) {
    drawParkingSpot(v[i], t, i);
  }
}

// TODO: implement
void drawParkingSpot(Vehicle v, Ticket tickets[], int spotID) {
  printf("-------------------------------------------------\n");
  printf("\t\tSPOT ID #%d\t\n", spotID);
  printf("%s\n\n", CAR_ART);
  printf("\tb: %s\ttype: %s\n", getBrandName(v.brand), getTypeName(v.type));
  printf("\tlicense: %s\n", v.license_plate.numeric, v.license_plate.region);
  printf("\t \n", getEngineName(v.engine));
  printf("\t oil price: %s\n", v.oil_price.as.string);

  Ticket ticket;
  bool ok = getTicketFromLicensePlate(v.license_plate, tickets, N, &ticket);
  // TODO: handle
  if (!ok) {
    puts("impossible state!");
  }

  time_t now = time(NULL);
  time_t difference = ticket.end_time - now;
  struct tm *local = localtime(&difference);
  char buf[64];
  strftime(buf, sizeof(buf), "%S", local);
  printf("\t tic: expires in: %s \n", buf);
  printf("-------------------------------------------------\n");
}
