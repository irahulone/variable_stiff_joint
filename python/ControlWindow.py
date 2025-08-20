import tkinter as tk
import serial
import threading
import time


ser = serial.Serial('COM3', 115200, timeout=1)


WINDOW_WIDTH = 400
WINDOW_HEIGHT = 400


TARGET_X_MIN = -700
TARGET_X_MAX = 700
TARGET_Y_MIN = -700
TARGET_Y_MAX = 700


current_x = 1000
current_y = 0
position_lock = threading.Lock()

def remap_coordinates(x, y):
    

    mapped_x = TARGET_X_MIN + (1-(y / WINDOW_HEIGHT)) * (TARGET_X_MAX - TARGET_X_MIN)
    

    mapped_y = TARGET_Y_MIN + (1-(x / WINDOW_WIDTH)) * (TARGET_Y_MAX - TARGET_Y_MIN)
    
    return mapped_x, mapped_y

def on_mouse_move(event):
    global current_x, current_y
    

    x = event.x
    y = event.y
    

    mapped_x, mapped_y = remap_coordinates(x, y)
    

    coord_label.config(text=f"X: {mapped_x:.1f}, Y: {mapped_y:.1f}")
    

    with position_lock:
        current_x = mapped_x
        current_y = mapped_y

def serial_sender():
    while True:
        try:
            with position_lock:
                x_data = f"{current_x:.1f}\n"
                y_data = f"{current_y:.1f}\n"

            
            #data = ser.readline().decode('utf-8').strip()
            #if data:
            #    print(f"Received: {data}")

            ser.write(x_data.encode())
            ser.write(y_data.encode())
            
            time.sleep(0.01)
            
        except Exception as e:
            print(f"Serial error: {e}")
            time.sleep(0.1)


root = tk.Tk()
root.title("Control Window")
root.geometry(f"{WINDOW_WIDTH}x{WINDOW_HEIGHT}") 
root.configure(bg='lightgray')


root.bind('<Motion>', on_mouse_move)


coord_label = tk.Label(root, text="Move mouse over window", 
                      font=('Arial', 12), bg='lightgray')
coord_label.pack(expand=True)


serial_thread = threading.Thread(target=serial_sender, daemon=True)
serial_thread.start()


try:
    root.mainloop()
finally:
    ser.close()