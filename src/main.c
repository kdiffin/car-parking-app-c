#include "../include/parking.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define CAR_ART                                                                \
  "\t\t   ___\n"                                                               \
  "\t\t _/___\\_\n"                                                            \
  "\t\t(o)---(o)"

void drawVehicles(VehicleArray *vehicles, TicketArray *tickets);
void drawParkingSpot(Vehicle vehicle, TicketArray *tickets, int spotID);
void welcome(VehicleArray *vehicles, TicketArray *tickets);
void cleanupParkingLot(VehicleArray *vehicles, TicketArray *tickets);

int main() {
  License l;
  License l2;
  bool ok = newLicensePlate("XXX", "123", &l);
  bool ok2 = newLicensePlate("YYY", "345", &l2);
  if (!ok || !ok2) {
    printf("bad license plate!");
    return 0;
  }

  VehicleArray vehicles = vehicleArrayCreate(2);
  vehicleArrayPush(
      &vehicles,
      (Vehicle){
          .license_plate = l,
          .brand = GNU,
          .engine = KERNEL,
          .type = OS,
          .oil_price = {.representation = STRING,
                        .as = {.string =
                                   "$99/g (this is an alternative timeline "
                                   "where the US has all of the oil on the "
                                   "planet so it's 99$ per gallon)"}},
      });
  vehicleArrayPush(&vehicles, (Vehicle){
                                  .license_plate = l2,
                                  .brand = PLAN9,
                                  .engine = KERNEL,
                                  .type = OS,
                                  .oil_price = {.representation = STRING,
                                                .as = {.string = "$120/g"}},
                              });

  time_t now = time(NULL);

  TicketArray tickets = ticketArrayCreate(2);
  ticketArrayPush(&tickets, (Ticket){
                                .start_time = now,
                                .end_time = now + 5,
                                .vehicle_license = l,
                            });
  ticketArrayPush(&tickets, (Ticket){
                                .start_time = now,
                                .end_time = now + 10,
                                .vehicle_license = l2,
                            });

  welcome(&vehicles, &tickets);

  vehicleArrayFree(&vehicles);
  ticketArrayFree(&tickets);
}

void cleanupParkingLot(VehicleArray *vehicles, TicketArray *tickets) {
  time_t now = time(NULL);
  for (int i = vehicles->count - 1; i >= 0; i--) {
    int idxTicket = getTicketFromLicensePlate(vehicles->items[i].license_plate,
                                              tickets->items, tickets->count);
    if (idxTicket == -1) {
      continue;
    }

    Ticket ticket = tickets->items[idxTicket];
    if (ticket.end_time <= now) {
      if (!ticketArrayDelete(tickets, idxTicket) ||
          !vehicleArrayDelete(vehicles, i)) {
        printf("unexpected state\n");
        abort();
      }
    }
  }
}

void welcome(VehicleArray *vehicles, TicketArray *tickets) {
  puts("welcome to parking!");
  puts("these are the cars inside of here:");
  puts("wait... loading cars...");
  puts("typ: type of vehicle; e: engine; b: brand;");
  sleep(1);
  drawVehicles(vehicles, tickets);
  while (1) {
    char promptAnswer;
    printf("What now? Book a ticket (T) Check parking lot (C): ");
    // this is the prompt
    scanf(" %c", &promptAnswer);
    switch (promptAnswer) {
    case 'C':
      cleanupParkingLot(vehicles, tickets);
      drawVehicles(vehicles, tickets);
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

void drawVehicles(VehicleArray *vehicles, TicketArray *tickets) {
  printf("%d Vehicles are parked in the parking lot.\n", vehicles->count);
  for (int i = 0; i < vehicles->count; i++) {
    drawParkingSpot(vehicles->items[i], tickets, i);
  }
}

// TODO: implement
void drawParkingSpot(Vehicle v, TicketArray *tickets, int spotID) {
  printf("-------------------------------------------------\n");
  printf("\t\tSPOT ID #%d\t\n", spotID);
  printf("%s\n\n", CAR_ART);
  printf("\tb: %s\ttype: %s\n", getBrandName(v.brand), getTypeName(v.type));
  printf("\t license: %s-%s\n", v.license_plate.numeric,
         v.license_plate.region);
  printf("\t e: %s \n", getEngineName(v.engine));
  printf("\t oil price: %s\n", v.oil_price.as.string);

  int idx = getTicketFromLicensePlate(v.license_plate, tickets->items,
                                      tickets->count);
  if (idx == -1) {
    puts("impossible state!");
    return;
  }
  Ticket ticket = tickets->items[idx];

  time_t now = time(NULL);
  time_t difference = ticket.end_time - now;
  struct tm *local = localtime(&difference);
  char buf[64];
  char buf2[64];
  strftime(buf, sizeof(buf), "%S", local);
  printf("\t tic: expires in: %s seconds\n", buf, buf2);
  printf("-------------------------------------------------\n");
}
