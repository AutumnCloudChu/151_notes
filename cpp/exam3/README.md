# exam 3 review
**`+` means method and `-` means attribute**

## ex2
```mermaid
graph TB;
    Shape["<b>Shape</b><br/>+ draw() const = 0<br/>+ move(dx, dy) = 0"]
    Rectangle["<b>Rectangle</b><br/>+ draw() const<br/>+ move(dx, dy)"]
    Square["<b>Square</b><br/>+ Square(loc, side)"]
    Circle["<b>Circle</b><br/>+ draw() const<br/>+ move(dx, dy)"]
    Bus["<b>Bus</b><br/>+ move(dx, dy)<br/>+ draw() const"<br/>- 6 windows, 1 front_window, 1 body, 2 wheels]

    Shape --> Rectangle
    Rectangle --> Square
    Shape --> Circle
    Bus
```

## ex3
```mermaid
graph TB;
    Ticket["Ticket<br/>+ get_size()<br/>+ get_id()<br/>+ Print()"]
    Passenger["Passenger<br/>+ get_size()<br/>+ get_size()<br/>+ Print()<br/>- ticket"]
    Bus["Bus<br/>+ bus_go()<br/>+ board<br/>+ drop()<br/>+ full()<br/>- passengers<br/>- seats<br/>- capacity"]
    Ticket
    Bus
    Passenger
```

## ex4
```mermaid
graph TB;
    Shape["Shape<br/>+ move<br/>+ draw"]
    Triangle["Triangle<br/>+ move<br/>+ draw"]
    Trapezium["Trapezium<br/>+ move<br/>+ draw"]
    Spacecraft["Spacecraft<br/>+ draw<br/>+ move<br/>- windows, legs, door, body, head, feets"]
    Shape-->Triangle
    Shape-->Trapezium
    Trapezium-->Rectangle
    Triangle-->Triangle90
    Triangle-->Triangle60
    Spacecraft
```

## ex5
```mermaid
graph TB;
    Creature["Creature<br/>+ attack<br/>+ over<br/>+ injured<br/>- stamina"]
    Gerb["Gerb<br/>"]
    Human["Human<br/>+ injuried<br/>- escape_p"]
    Fight["Fight<br/>- Human<br/>- Gerb"]
    Creature-->Human
    Creature-->Gerb
```