COMMANDS = {"F", "B", "L", "R", "S", "P1", "P0", "X"}

def classify_command(command):
    command = command.strip().upper()
    if command in COMMANDS:
        return ("basic", command)
    if len(command) > 1 and command[0] in ("A", "B") and command[1:].isdigit():
        angle = int(command[1:])
        if 0 <= angle <= 180:
            return ("servo", command[0], angle)
    return ("invalid",)

def test_basic_commands():
    assert classify_command("F") == ("basic", "F")
    assert classify_command("P1") == ("basic", "P1")

def test_servo_commands():
    assert classify_command("A90") == ("servo", "A", 90)
    assert classify_command("B180") == ("servo", "B", 180)

def test_invalid_commands():
    assert classify_command("A181") == ("invalid",)
    assert classify_command("HELLO") == ("invalid",)
