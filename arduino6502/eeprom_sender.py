import io
import serial
import sys
import time

SIZE_32K = 32*1024

DEBUG = False

def main():
    if len(sys.argv) != 2:
        print('Usage: python eeprom_sender.py <image_file>')
        return
    
    path = sys.argv[1]
    with open(path, 'rb') as f:
        image = f.read()
    
    if len(image) != SIZE_32K:
        print(f'Image file is the wrong size.\nGiven {len(image)} bytes.\nExpected {SIZE_32K} bytes.')
        return

    serial_port = serial.Serial('/dev/ttyUSB0', 500000, timeout=1)

    # wait for ready
    while readline(serial_port) != 'READY':
        time.sleep(0.1)

    writeline(serial_port, 'WRITE')

    # Wait for ready
    while readline(serial_port) != 'WRITE_READY':
        time.sleep(0.1)
    print('READY')

    # Send ready response
    writeline(serial_port, 'WRITE_READY')
    
    # Write the image
    while (message := readline(serial_port)) != 'WRITE COMPLETE':
        if message.startswith('KB'):
            n = int(message[2:])
            bytes_written = serial_port.write(image[n*1024:(n+1)*1024])
            if DEBUG: print(f'Wrote {bytes_written} bytes')
        else:
            print_nonempty(message)
    
    # Print any remaining output
    while (message := readline(serial_port)) != 'DONE':
        print_nonempty(message)

    print('Image writing complete.')
    print()
    print('!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!')
    print("!!  Don't forget to reset the computer !!")
    print('!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!')

def writeline(serial_port, message):
    if DEBUG: print(f'> {message}')
    serial_port.write(f'{message}\n'.encode('utf-8'))

def readline(serial_port):
    msg = serial_port.read_until(b'\n').decode('utf-8').strip()
    if DEBUG: print(f'< {msg}')
    return msg

def print_nonempty(message):
    if message is not None and message != '': print(message)

if __name__ == "__main__":
    main()
