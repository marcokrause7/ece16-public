from ECE16Lib.Communication import Communication
import time


if __name__ == "__main__":
  try:
    comms = Communication("/dev/cu.usbserial-210", 115200)
    comms.clear()
    time.sleep(3)
    start_time = time.time()
    for i in range(0,30):
        elapsed = time.time() - start_time
        comms.send_message(f"{elapsed:.4f} seconds")
        time.sleep(0.1)
        comms.receive_message()
        time.sleep(0.9)
    print("Normal program execution finished")
  except KeyboardInterrupt:
    print("User stopped the program with CTRL+C input")
  finally:
    comms.close()
    print("Cleaning up and exiting the the program")