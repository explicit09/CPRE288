import turtle
import tkinter as tk
import time 
import socket
import numpy as np
import threading
import os  
import matplotlib.pyplot as plt

def main():
    global window
    window = tk.Tk()

    global gui_send_message
    gui_send_message = "wait\n"

    canvas = tk.Canvas(window)
    canvas.config(width=1650, height=1200)
    canvas.pack(side=tk.LEFT)
    screen = turtle.TurtleScreen(canvas)
    screen.bgcolor("brown")

    global cybot
    cybot = turtle.RawTurtle(screen, shape="triangle")
    cybot.color("blue")
    cybot.pensize(2)

    global Last_command_Label  # Made global so that Client function (socket_thread) can modify
    Last_command_Label = tk.Label(text="Last Command Sent: ") # Creat a Label
    Last_command_Label.pack()

    move_command_Button = tk.Button(text ="Foward", command = send_move_forward)
    move_command_Button.pack() 

    tk.Button(text="Backward", command=send_move_backward).pack()
    tk.Button(text="Left", command=send_turn_left).pack()
    tk.Button(text="Right", command=send_turn_right).pack()
    tk.Button(text="Scan 180", command=scan_180).pack()
    tk.Button(text="Scan 360", command=scan_360).pack()
    tk.Button(text="Point the servo", command=point_servo).pack()
    tk.Button(text="Right 90", command=right_90).pack()
    tk.Button(text="Left 90", command=left_90).pack()
    tk.Button(text="Right 180", command=right_180).pack()
    tk.Button(text="Left 180", command=left_180).pack()

    my_thread = threading.Thread(target=socket_thread) # Creat the thread
    my_thread.start()

    window.mainloop()

def send_move_forward():
    global gui_send_message 
    gui_send_message = "w\n"

def send_move_backward():
    global gui_send_message
    gui_send_message = "s\n"

def send_turn_left():
    global gui_send_message
    gui_send_message = "a\n"

def send_turn_right():
    global gui_send_message
    gui_send_message = "d\n"
    
def scan_180():
    global gui_send_message
    gui_send_message = "m\n"
    
def scan_360():
    global gui_send_message
    gui_send_message = "p\n"

def point_servo():
    global gui_send_message
    gui_send_message = "r\n"

def right_90():
    global gui_send_message
    gui_send_message = "b\n"

def left_90():
    global gui_send_message
    gui_send_message = "c\n"

def right_180():
    global gui_send_message
    gui_send_message = "g\n"

def left_180():
    global gui_send_message
    gui_send_message = "f\n"

    
def plot_graph(cybot_stream, scan_deg):
    angle_degrees = []
    angle_radians = []
    distance = []

    print("Requested Sensor scan from Cybot:\n")
    rx_message = bytearray(1) # Initialize a byte array

    while (rx_message.decode() != "end\n"): # Collect sensor data until "END" recieved
        rx_message = cybot_stream.readline()   # Wait for sensor response, readline expects message to end with "\n"
        data = rx_message.split()    # Split line into columns (by default delineates columns by whitespace)
        #print(data)
        try:
            angle_degrees.append(float(data[0].decode()))  # Column 0 holds the angle at which distance was measured
            distance.append(float(data[1].decode()))       # Column 1 holds the distance that was measured at a given angle
            print(rx_message.decode()) # Convert message from bytes to String (i.e., decode), then print
        except:
            print(data)

    # Convert python sequence (list of strings) into a numpy array
    angle_degrees = np.array(angle_degrees) # Avoid "TypeError: can't multiply sequence by non-int of type float"
                                                    # Link for more info: https://www.freecodecamp.org/news/typeerror-cant-multiply-sequence-by-non-int-of-type-float-solved-python-error/
                                                    
    angle_radians = (np.pi/180) * angle_degrees # Convert degrees into radians

    window.after(0, show_scan, angle_radians, distance, scan_deg)

def show_scan(angle_radians, distance, scan_deg):
    fig, ax = plt.subplots(subplot_kw={'projection': 'polar'}) # One subplot of type polar
    ax.plot(angle_radians, distance, color='r', linewidth=4.0)  # Plot distance verse angle (in radians), using red, line width 4.0
    ax.set_xlabel('Distance (cm)', fontsize = 14.0)  # Label x axis
    ax.set_ylabel('Angle (degrees)', fontsize = 14.0) # Label y axis
    ax.xaxis.set_label_coords(0.5, 0.15) # Modify location of x axis label (Typically do not need or want this)
    ax.tick_params(axis='both', which='major', labelsize=14) # set font size of tick labels
    ax.set_rmax(60)                    # Saturate distance at 2.5 meters
    ax.set_rticks([0, 15, 30, 45, 60])   # Set plot "distance" tick marks at .5, 1, 1.5, 2, and 2.5 meters
    ax.set_rlabel_position(-22.5)     # Adjust location of the radial labels
    ax.set_thetamax(scan_deg)              # Saturate angle to 180 degrees
    if(scan_deg == 180):
        ax.set_xticks(np.arange(0,np.pi+.1,np.pi/4)) # Set plot "angle" tick marks to pi/4 radians (i.e., displayed at 45 degree) increments
                                            # Note: added .1 to pi to go just beyond pi (i.e., 180 degrees) so that 180 degrees is displayed
    else:
        ax.set_xticks(np.arange(0,np.pi+np.pi,np.pi/6)) # Set plot "angle" tick marks to pi/4 radians (i.e., displayed at 45 degree) increments
    ax.grid(True)                     # Show grid lines

    # Create title for plot (font size = 14pt, y & pad controls title vertical location)
    ax.set_title("Polar Plot of CyBot Sensor Scan from 0 to 180 Degrees", size=14, y=1.0, pad=-24) 
    plt.show(block=False)   

def socket_thread():
    # Define Globals
    global Last_command_Label # GUI label for displaying the last command sent to the Cybot
    global gui_send_message   # Command that the GUI has requested be sent to the Cybot

    # TCP Socket BEGIN (See Echo Client example): https://realpython.com/python-sockets/#echo-client-and-server
    HOST = "192.168.1.1"  # The server's hostname or IP address
    PORT = 288        # The port used by the server
    cybot_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)  # Create a socket object
    cybot_socket.connect((HOST, PORT))   # Connect to the socket  (Note: Server must first be running)
                    
    cybot_stream = cybot_socket.makefile("rbw", buffering=0)  # makefile creates a file object out of a socket:  https://pythontic.com/modules/socket/makefile
    # TCP Socket END

    # Send some text: Either 1) Choose "Hello" or 2) have the user enter text to send
    send_message = "Hello\n"                            # 1) Hard code message to "Hello", or
    # send_message = input("Enter a message:") + '\n'   # 2) Have user enter text
    gui_send_message = "wait\n"  # Initialize GUI command message to wait                                

    cybot_stream.write(send_message.encode()) # Convert String to bytes (i.e., encode), and send data to the server

    print("Sent to server: " + send_message) 

    # Send messges to server until user sends "quit"
    while send_message != 'quit\n':
        
        # Update the GUI to display command being sent to the CyBot
        command_display = "Last Command Sent:\t" + send_message
        window.after(0, Last_command_Label.config,
            {"text": command_display})

        # Check if a sensor scan command has been sent
        if (send_message == "m\n"):
            plot_graph(cybot_stream, 180)
        elif (send_message == "p\n"):
            plot_graph(cybot_stream, 360)
        else:                
            print("Waiting for server reply\n")
            rx_message = cybot_stream.readline()      # Wait for a message, readline expects message to end with "\n"
            print("Got a message from server: " + rx_message.decode() + "\n") # Convert message from bytes to String (i.e., decode)

            if send_message in ("w\n", "s\n", "a\n", "d\n", "b\n", "c\n", "g\n", "f\n", "r\n"):
                while rx_message.decode().strip() != "end":
                    rx_message = cybot_stream.readline()
                    if not rx_message:
                        return
                    print(rx_message.decode())

                if send_message == "w\n":
                    window.after(0, cybot.forward, 5)
                elif send_message == "s\n":
                    window.after(0, cybot.backward, 5)
                elif send_message == "a\n":
                    window.after(0, cybot.left, 5.625)
                elif send_message == "d\n":
                    window.after(0, cybot.right, 5.625)
                elif send_message == "b\n":
                    window.after(0, cybot.right, 90)
                elif send_message == "c\n":
                    window.after(0, cybot.left, 90)
                elif send_message == "g\n":
                    window.after(0, cybot.right, 180)
                elif send_message == "f\n":
                    window.after(0, cybot.left, 180)
                elif send_message == "r\n":
                    window.after(0, cybot.right, 0)

        # Choose either: 1) Idle wait, or 2) Request a periodic status update from the Cybot
        # 1) Idle wait: for gui_send_message to be updated by the GUI
        while gui_send_message == "wait\n": 
                time.sleep(.1)  # Sleep for .1 seconds
        send_message = gui_send_message

        # 2) Request a periodic Status update from the Cybot:
        # every .1 seconds if GUI has not requested to send a new command
        #time.sleep(.1)
        #if(gui_send_message == "wait\n"):   # GUI has not requested a new command
        #        send_message = "status\n"   # Request a status update from the Cybot
        #else:
        #        send_message = gui_send_message  # GUI has requested a new command

        gui_send_message = "wait\n"  # Reset gui command message request to wait                        

        cybot_stream.write(send_message.encode()) # Convert String to bytes (i.e., encode), and send data to the server
            
    print("Client exiting, and closing file descriptor, and/or network socket\n")
    time.sleep(2) # Sleep for 2 seconds
    cybot_stream.close() # Close file object associated with the socket or UART
    cybot_socket.close()  # Close the socket (NOTE: comment out if using UART interface, only use for network socket option)


main()