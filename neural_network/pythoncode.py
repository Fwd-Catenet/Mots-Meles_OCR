import os
import shutil
import sys
import subprocess
import signal
import msvcrt  # For Windows-based single-character input
import time

# Configuration
source_dir = "letters"  # Replace with your source directory path
output_dir = "train"    # Directory to save categorized images

# Create the output directory if it doesn't exist
if not os.path.exists(output_dir):
    os.makedirs(output_dir)

def get_single_char():
    """
    Read a single character from stdin without waiting for Enter.
    """
    print("Press a single letter key to categorize the image (A-Z): ", end='', flush=True)
    char = msvcrt.getch()  # Read a single byte
    try:
        # Decode the byte to a string and convert to uppercase
        char = char.decode('utf-8').upper()
    except UnicodeDecodeError:
        # If decoding fails, return an empty string
        char = ''
    print(char)  # Echo the character
    return char

def categorize_images(source_directory, destination_directory):
    """
    Categorize images by displaying them and moving them to labeled folders based on user input.
    """
    # List all image files in the source directory
    image_files = [f for f in os.listdir(source_directory)
                   if f.lower().endswith(('.png', '.jpg', '.jpeg'))]

    total_images = len(image_files)
    if total_images == 0:
        print(f"No images found in {source_directory}. Exiting.")
        return

    print(f"Found {total_images} images in '{source_directory}'. Starting categorization...\n")

    for index, image_file in enumerate(image_files, start=1):
        image_path = os.path.join(source_directory, image_file)

        # Start MS Paint to display the image
        try:
            # Launch MS Paint with the image
            paint_process = subprocess.Popen(["mspaint.exe", image_path])
        except FileNotFoundError:
            print("MS Paint not found. Please ensure MS Paint is installed on your system.")
            return
        except Exception as e:
            print(f"Failed to open image {image_file} with MS Paint: {e}")
            continue

        # Allow MS Paint to fully open the image
        time.sleep(1)  # Adjust if necessary

        # Prompt user for a single character input
        while True:
            letter = get_single_char()
            if letter.isalpha() and len(letter) == 1:
                break
            else:
                print("Invalid input. Please press a single letter key (A-Z).")

        # Terminate MS Paint
        try:
            # First, try to gracefully close MS Paint
            paint_process.terminate()
            paint_process.wait(timeout=5)
        except subprocess.TimeoutExpired:
            # If it doesn't close, force kill
            paint_process.kill()
            paint_process.wait()
        except Exception as e:
            print(f"Error closing MS Paint: {e}")

        # Define the target directory based on the letter
        letter_dir = os.path.join(destination_directory, letter)
        if not os.path.exists(letter_dir):
            os.makedirs(letter_dir)

        # Define the new filename with a consistent naming format
        new_filename = f"{letter}-wordsHX-{index}.png"
        new_path = os.path.join(letter_dir, new_filename)

        # Copy and rename the image to the target directory
        try:
            shutil.copy(image_path, new_path)
            print(f"Saved '{image_file}' as '{new_path}'\n")
        except Exception as e:
            print(f"Failed to copy image '{image_file}' to '{new_path}': {e}\n")

    print("Processing complete! All images have been categorized.")

if __name__ == "__main__":
    categorize_images(source_dir, output_dir)
