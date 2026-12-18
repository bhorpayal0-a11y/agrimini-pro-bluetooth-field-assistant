"""Optional PC-side Bluetooth serial test. Requires pyserial and a paired COM port."""
import argparse
import serial

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--port", required=True, help="Paired Bluetooth COM port or serial device")
    parser.add_argument("--baud", type=int, default=9600)
    parser.add_argument("--command", default="S")
    args = parser.parse_args()
    with serial.Serial(args.port, args.baud, timeout=2) as link:
        link.write((args.command.strip() + "\n").encode("utf-8"))
        print(link.readline().decode("utf-8", errors="replace").strip())

if __name__ == "__main__":
    main()
