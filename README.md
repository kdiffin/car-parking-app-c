# post dev / recap 

`2026-28-2026` this was a school project where we had to choose from several different projects to build. I chose a parking simulator and built that where all the cars are branded based on fun stuff related to computing!

<p align="center">
  <img width="956" alt="image" src="https://github.com/user-attachments/assets/7460915a-8feb-42a4-b9fe-7019753c5c31" />
</p>

# stuff i wrote during dev

hi

I will overengineer this project :b

`2026-12-24 16:39` this thing below is deprecated. I couldn't figure out how to do dependency injection in C, nor did I care enough to do so.

<p align="center">
architecture (proposed for now)
</p>
<p align="center">
  <img src="./architecture.png" width="400" alt="Description">
</p>

## devlog

`2026-11-29 17:30`

starting to write some code

## pre-dev

### requirements

build a functional parking system

users must be able to park their car inside of a mall parking lot.

they should get a ticket first which allows them to park from time X to time Y at a spot.

### invariants

- two cars cannot park in the same spot
- when a ticket end time reaches, the spot must be freed
- a car cannot have multiple active tickets
- a ticket must reference a valid parking spot

### error handling / failure states

user tries to get another ticket while one is active: return an error in the terminal.

user tries to get a ticket while all the spots are full: tell the user to come back when the ticket with the closest end time will be freed.

### module boundaries

`cli` --> the CLI logic; has an interface which storage has a concrete implementation of (dependency injection)
`storage` --> the storage layer
`parking (business logic)` --> the layer which has generators for the structs, keeps the business logic, and has the return types for the interfaces
