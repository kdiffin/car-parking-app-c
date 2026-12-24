#include "../include/parking.h"
#include "../include/storage.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define CAR_ART                                                                \
  "\t\t   ___\n"                                                               \
  "\t\t _/___\\_\n"                                                            \
  "\t\t(o)---(o)"

void cleanupParkingLot(VehicleArray *vehicles, TicketArray *tickets);
void drawParkingSpot(Vehicle v, TicketArray *tickets, int spotID);
void drawVehicles(VehicleArray *vehicles, TicketArray *tickets,
                  int filter_brand);
void drawVehiclesSorted(VehicleArray *vehicles, TicketArray *tickets,
                        const char *field);
bool shouldSwap(VehicleArray *vehicles, TicketArray *tickets, int ia, int ib,
                const char *field);
void bookInteractive(VehicleArray *vehicles, TicketArray *tickets);
void evictInteractive(VehicleArray *vehicles, TicketArray *tickets);
void filterInteractive(VehicleArray *vehicles, TicketArray *tickets);
void runMenu(VehicleArray *vehicles, TicketArray *tickets);
void printUsage(const char *prog);
int runCli(int argc, char *argv[], VehicleArray *vehicles,
           TicketArray *tickets);

int main(int argc, char *argv[]) {
  srand((unsigned int)time(NULL));

  VehicleArray vehicles;
  TicketArray tickets;

  if (!loadParkingData(STORAGE_FILE, &vehicles, &tickets)) {
    printf("No saved data found in %s. Starting empty.\n", STORAGE_FILE);
    vehicles = vehicleArrayCreate(2);
    tickets = ticketArrayCreate(2);
  }

  cleanupParkingLot(&vehicles, &tickets);

  int exit_code = 0;
  if (argc > 1) {
    exit_code = runCli(argc, argv, &vehicles, &tickets);
  } else {
    runMenu(&vehicles, &tickets);
  }

  saveParkingData(STORAGE_FILE, &vehicles, &tickets);
  vehicleArrayFree(&vehicles);
  ticketArrayFree(&tickets);
  return exit_code;
}

void printUsage(const char *prog) {
  printf("Usage:\n");
  printf("  %s                       Interactive menu\n", prog);
  printf(
      "  %s list [brand]          Show parked cars (optional brand filter)\n",
      prog);
  printf(
      "  %s sort [field]          Sort by plate, brand, engine, type, oil, or "
      "expiry\n",
      prog);
  printf("  %s evict <XXX-123>       Evict a car\n", prog);
  printf("  %s book <XXX-123> <brand> <engine> <type> <minutes> [oil_price]\n",
         prog);
}

int runCli(int argc, char *argv[], VehicleArray *vehicles,
           TicketArray *tickets) {
  char *cmd = argv[1];

  if (strcmp(cmd, "list") == 0) {
    int filter_brand = -1;
    if (argc >= 3) {
      Brand b;
      if (!parseBrand(argv[2], &b)) {
        printf("Unknown brand: %s\n", argv[2]);
        return 1;
      }
      filter_brand = b;
    }
    drawVehicles(vehicles, tickets, filter_brand);
    return 0;
  }

  if (strcmp(cmd, "sort") == 0) {
    const char *field = (argc >= 3) ? argv[2] : "expiry";
    if (strcmp(field, "plate") != 0 && strcmp(field, "brand") != 0 &&
        strcmp(field, "engine") != 0 && strcmp(field, "type") != 0 &&
        strcmp(field, "oil") != 0 && strcmp(field, "expiry") != 0) {
      printf("Unknown sort field: %s\n", field);
      printf("Use one of: plate, brand, engine, type, oil, expiry\n");
      return 1;
    }
    drawVehiclesSorted(vehicles, tickets, field);
    return 0;
  }

  if (strcmp(cmd, "evict") == 0) {
    if (argc < 3) {
      printf("Usage: %s evict <XXX-123>\n", argv[0]);
      return 1;
    }
    License plate;
    if (!parseLicensePlate(argv[2], &plate)) {
      printf("Bad plate format. Use XXX-123.\n");
      return 1;
    }
    const char *reason = NULL;
    if (!evictVehicle(vehicles, tickets, plate, &reason)) {
      printf("Car %s-%s not found.\n", plate.region, plate.numeric);
      return 1;
    }
    printf("Car %s-%s evicted: %s\n", plate.region, plate.numeric, reason);
    saveParkingData(STORAGE_FILE, vehicles, tickets);
    return 0;
  }

  if (strcmp(cmd, "book") == 0) {
    if (argc < 7) {
      printf("Usage: %s book <XXX-123> <brand> <engine> <type> <minutes> "
             "[oil_price]\n",
             argv[0]);
      return 1;
    }
    License plate;
    Brand brand;
    Engine engine;
    Type type;
    if (!parseLicensePlate(argv[2], &plate) || !parseBrand(argv[3], &brand) ||
        !parseEngine(argv[4], &engine) || !parseType(argv[5], &type)) {
      printf("Invalid plate, brand, engine, or type.\n");
      return 1;
    }
    long minutes = strtol(argv[6], NULL, 10);
    if (minutes <= 0) {
      printf("Minutes must be > 0.\n");
      return 1;
    }
    char *oil = (argc >= 8) ? argv[7] : "$100/g";
    Vehicle v = {
        .license_plate = plate,
        .brand = brand,
        .engine = engine,
        .type = type,
        .oil_price = {.representation = STRING, .as = {.string = oil}},
        .wheels = 4,
    };
    if (!bookTicket(vehicles, tickets, v, minutes * 60L)) {
      printf("Car %s-%s already has an active ticket.\n", plate.region,
             plate.numeric);
      return 1;
    }
    saveParkingData(STORAGE_FILE, vehicles, tickets);
    printf("Booked %s-%s for %ld minute(s).\n", plate.region, plate.numeric,
           minutes);
    return 0;
  }

  printUsage(argv[0]);
  return 1;
}

void runMenu(VehicleArray *vehicles, TicketArray *tickets) {
  puts("welcome to parking!");
  drawVehicles(vehicles, tickets, -1);

  while (1) {
    char choice;
    printf("\n(C)heck  (F)ilter  (S)ort  (T)icket  (E)vict  (Q)uit: ");
    if (scanf(" %c", &choice) != 1) {
      break;
    }

    if (choice == 'C' || choice == 'c') {
      cleanupParkingLot(vehicles, tickets);
      drawVehicles(vehicles, tickets, -1);
    } else if (choice == 'F' || choice == 'f') {
      cleanupParkingLot(vehicles, tickets);
      filterInteractive(vehicles, tickets);
    } else if (choice == 'S' || choice == 's') {
      cleanupParkingLot(vehicles, tickets);
      int opt = 0;
      printf("Sort by: 1) Plate  2) Brand  3) Engine  4) Type  5) Oil  "
             "6) Expiry: ");
      if (scanf("%d", &opt) != 1) {
        printf("Invalid choice.\n");
      } else if (opt == 1) {
        drawVehiclesSorted(vehicles, tickets, "plate");
      } else if (opt == 2) {
        drawVehiclesSorted(vehicles, tickets, "brand");
      } else if (opt == 3) {
        drawVehiclesSorted(vehicles, tickets, "engine");
      } else if (opt == 4) {
        drawVehiclesSorted(vehicles, tickets, "type");
      } else if (opt == 5) {
        drawVehiclesSorted(vehicles, tickets, "oil");
      } else if (opt == 6) {
        drawVehiclesSorted(vehicles, tickets, "expiry");
      } else {
        printf("Invalid choice.\n");
      }
    } else if (choice == 'T' || choice == 't') {
      cleanupParkingLot(vehicles, tickets);
      bookInteractive(vehicles, tickets);
    } else if (choice == 'E' || choice == 'e') {
      evictInteractive(vehicles, tickets);
    } else if (choice == 'Q' || choice == 'q') {
      return;
    } else {
      printf("Choose one of: C, F, S, T, E, Q.\n");
    }
  }
}

void filterInteractive(VehicleArray *vehicles, TicketArray *tickets) {
  for (int i = 0; i < BRAND_COUNT; i++) {
    printf("  %2d) %s\n", i, getBrandName((Brand)i));
  }
  int brand = -1;
  printf("Brand number: ");
  if (scanf("%d", &brand) != 1 || brand < 0 || brand >= BRAND_COUNT) {
    printf("Invalid brand.\n");
    return;
  }
  drawVehicles(vehicles, tickets, brand);
}

void bookInteractive(VehicleArray *vehicles, TicketArray *tickets) {
  char input[32];
  License plate;
  printf("License plate (XXX-123): ");
  if (scanf("%31s", input) != 1 || !parseLicensePlate(input, &plate)) {
    printf("Bad plate format. Use XXX-123.\n");
    return;
  }
  if (getTicketFromLicensePlate(plate, tickets->items, tickets->count) != -1) {
    printf("Car %s-%s already has an active ticket.\n", plate.region,
           plate.numeric);
    return;
  }

  for (int i = 0; i < BRAND_COUNT; i++) {
    printf("  %2d) %s\n", i, getBrandName((Brand)i));
  }
  int brand = -1;
  printf("Brand number: ");
  if (scanf("%d", &brand) != 1 || brand < 0 || brand >= BRAND_COUNT) {
    printf("Invalid brand.\n");
    return;
  }

  for (int i = 0; i < ENGINE_COUNT; i++) {
    printf("  %d) %s\n", i, getEngineName((Engine)i));
  }
  int engine = -1;
  printf("Engine number: ");
  if (scanf("%d", &engine) != 1 || engine < 0 || engine >= ENGINE_COUNT) {
    printf("Invalid engine.\n");
    return;
  }

  for (int i = 0; i < TYPE_COUNT; i++) {
    printf("  %2d) %s\n", i, getTypeName((Type)i));
  }
  int type = -1;
  printf("Type number: ");
  if (scanf("%d", &type) != 1 || type < 0 || type >= TYPE_COUNT) {
    printf("Invalid type.\n");
    return;
  }

  long minutes = 0;
  printf("Duration (minutes): ");
  if (scanf("%ld", &minutes) != 1 || minutes <= 0) {
    printf("Duration must be > 0.\n");
    return;
  }

  Vehicle v = {
      .license_plate = plate,
      .brand = (Brand)brand,
      .engine = (Engine)engine,
      .type = (Type)type,
      .oil_price = {.representation = STRING, .as = {.string = "$100/g"}},
      .wheels = 4,
  };

  if (!bookTicket(vehicles, tickets, v, minutes * 60L)) {
    printf("Could not book ticket.\n");
    return;
  }

  saveParkingData(STORAGE_FILE, vehicles, tickets);
  printf("Booked %s-%s for %ld minute(s).\n", plate.region, plate.numeric,
         minutes);
}

void evictInteractive(VehicleArray *vehicles, TicketArray *tickets) {
  char input[32];
  License plate;
  printf("License plate to evict (XXX-123): ");
  if (scanf("%31s", input) != 1 || !parseLicensePlate(input, &plate)) {
    printf("Bad plate format. Use XXX-123.\n");
    return;
  }

  const char *reason = NULL;
  if (!evictVehicle(vehicles, tickets, plate, &reason)) {
    printf("Car %s-%s not found.\n", plate.region, plate.numeric);
    return;
  }

  saveParkingData(STORAGE_FILE, vehicles, tickets);
  printf("Car %s-%s evicted: %s\n", plate.region, plate.numeric, reason);
}

void cleanupParkingLot(VehicleArray *vehicles, TicketArray *tickets) {
  time_t now = time(NULL);
  bool changed = false;

  for (int i = vehicles->count - 1; i >= 0; i--) {
    int idx = getTicketFromLicensePlate(vehicles->items[i].license_plate,
                                        tickets->items, tickets->count);
    if (idx == -1) {
      continue;
    }
    if (tickets->items[idx].end_time <= now) {
      ticketArrayDelete(tickets, idx);
      vehicleArrayDelete(vehicles, i);
      changed = true;
    }
  }

  if (changed) {
    saveParkingData(STORAGE_FILE, vehicles, tickets);
  }
}

void drawVehicles(VehicleArray *vehicles, TicketArray *tickets,
                  int filter_brand) {
  int shown = 0;
  for (int i = 0; i < vehicles->count; i++) {
    if (filter_brand != -1 && (int)vehicles->items[i].brand != filter_brand) {
      continue;
    }
    drawParkingSpot(vehicles->items[i], tickets, i);
    shown++;
  }
  printf("%d vehicle(s) shown.\n", shown);
}

bool shouldSwap(VehicleArray *vehicles, TicketArray *tickets, int ia, int ib,
                const char *field) {
  Vehicle *a = &vehicles->items[ia];
  Vehicle *b = &vehicles->items[ib];

  if (strcmp(field, "plate") == 0) {
    int cmp = strcmp(a->license_plate.region, b->license_plate.region);
    if (cmp == 0) {
      cmp = strcmp(a->license_plate.numeric, b->license_plate.numeric);
    }
    return cmp > 0;
  }
  if (strcmp(field, "brand") == 0) {
    return strcmp(getBrandName(a->brand), getBrandName(b->brand)) > 0;
  }
  if (strcmp(field, "engine") == 0) {
    return strcmp(getEngineName(a->engine), getEngineName(b->engine)) > 0;
  }
  if (strcmp(field, "type") == 0) {
    return strcmp(getTypeName(a->type), getTypeName(b->type)) > 0;
  }
  if (strcmp(field, "oil") == 0) {
    return strcmp(a->oil_price.as.string, b->oil_price.as.string) > 0;
  }

  // Default: sort by expiry (soonest first).
  int ta = getTicketFromLicensePlate(a->license_plate, tickets->items,
                                     tickets->count);
  int tb = getTicketFromLicensePlate(b->license_plate, tickets->items,
                                     tickets->count);
  if (ta == -1 || tb == -1) {
    return false;
  }
  return tickets->items[ta].end_time > tickets->items[tb].end_time;
}

void drawVehiclesSorted(VehicleArray *vehicles, TicketArray *tickets,
                        const char *field) {
  int count = vehicles->count;
  if (count == 0) {
    printf("0 vehicle(s) shown.\n");
    return;
  }

  int *order = malloc(sizeof(int) * (size_t)count);
  for (int i = 0; i < count; i++) {
    order[i] = i;
  }

  // this is kind of like qsort lol
  for (int i = 0; i < count - 1; i++) {
    for (int j = 0; j < count - 1 - i; j++) {
      if (shouldSwap(vehicles, tickets, order[j], order[j + 1], field)) {
        int tmp = order[j];
        order[j] = order[j + 1];
        order[j + 1] = tmp;
      }
    }
  }

  for (int i = 0; i < count; i++) {
    drawParkingSpot(vehicles->items[order[i]], tickets, order[i]);
  }
  printf("%d vehicle(s) shown (sorted by %s).\n", count, field);
  free(order);
}

void drawParkingSpot(Vehicle v, TicketArray *tickets, int spotID) {
  printf("-------------------------------------------------\n");
  printf("\t\tSPOT ID #%d\t\n", spotID);
  printf("%s\n\n", CAR_ART);
  printf("\tb: %s\ttype: %s\n", getBrandName(v.brand), getTypeName(v.type));
  printf("\t license: %s-%s\n", v.license_plate.region,
         v.license_plate.numeric);
  printf("\t e: %s \n", getEngineName(v.engine));
  printf("\t oil price: %s\n", v.oil_price.as.string);

  int idx = getTicketFromLicensePlate(v.license_plate, tickets->items,
                                      tickets->count);
  if (idx == -1) {
    printf("\t tic: missing\n");
    printf("-------------------------------------------------\n");
    return;
  }

  long long diff = (long long)(tickets->items[idx].end_time - time(NULL));
  if (diff < 0) {
    diff = 0;
  }
  long long days = diff / 86400;
  long long hours = (diff % 86400) / 3600;
  long long minutes = (diff % 3600) / 60;
  long long seconds = diff % 60;
  printf("\t tic: expires in: %lldd %lldh %lldm %llds\n", days, hours, minutes,
         seconds);
  printf("-------------------------------------------------\n");
}
