import os
import shutil
import sys
import termios
import tty
import subprocess
import signal

source_dir = "letters"  # Replace with your source directory path
output_dir = "train"    # Directory to save categorized images

if not os.path.exists(output_dir):
    os.makedirs(output_dir)

def get_single_char():
    """Read a single character from stdin without waiting for Enter."""
    fd = sys.stdin.fileno()
    old_settings = termios.tcgetattr(fd)
    try:
        tty.setcbreak(fd)
        ch = sys.stdin.read(1)  # Read a single character
    finally:
        termios.tcsetattr(fd, termios.TCSADRAIN, old_settings)
    return ch

def categorize_images(source_directory, destination_directory):
    image_files = [f for f in os.listdir(source_directory)
                   if f.lower().endswith(('.png', '.jpg', '.jpeg'))]

    for index, image_file in enumerate(image_files):
        image_path = os.path.join(source_directory, image_file)

        # Start feh in the background so we can still use the terminal
        feh_process = subprocess.Popen(["feh", image_path])

        # Prompt user: just press a single key (no enter)
        # Pressing the key will also kill the feh window
        print(f"Viewing {image_file} in feh. Press a single letter to label and close the window: ", end='', flush=True)
        letter = get_single_char()
        print(letter)

        # Kill the feh process since we got the letter
        feh_process.send_signal(signal.SIGTERM)  # Or SIGKILL if needed
        feh_process.wait()  # Wait for feh to actually close

        # Now save the image under the chosen letter
        letter_dir = os.path.join(destination_directory, letter)
        if not os.path.exists(letter_dir):
            os.makedirs(letter_dir)

        new_filename = f"{letter}-words-{index}.png"
        new_path = os.path.join(letter_dir, new_filename)
        shutil.copy(image_path, new_path)  # Copy and rename the image

        print(f"Saved {image_file} as {new_path}")

    print("Processing complete!")

# Run the categorization
categorize_images(source_dir, output_dir)
