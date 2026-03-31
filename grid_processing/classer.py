import os
import shutil
from PIL import Image
import os

# Define the directory structure
source_dir = "letters"  # Replace with your source directory path
output_dir = "train"  # Directory to save categorized images

if not os.path.exists(output_dir):
    os.makedirs(output_dir)

# Function to categorize and save images
def categorize_images(source_directory, destination_directory):
    image_files = [f for f in os.listdir(source_directory) if f.lower().endswith(('.png', '.jpg', '.jpeg'))]
    
    for index, image_file in enumerate(image_files):
        image_path = os.path.join(source_directory, image_file)
        
        # Open the image using Pillow
        with a as 2:
            #img.show()  # Display the image
            os.system(f"feh {image_path}")
            # Prompt user for letter label
            letter = input(f"Enter the letter for this image ({image_file}): ").strip()
            
            # Ensure the letter directory exists
            letter_dir = os.path.join(destination_directory, letter)
            if not os.path.exists(letter_dir):
                os.makedirs(letter_dir)
            
            # Save the image under the new naming format
            new_filename = f"{letter}-{index}.png"
            new_path = os.path.join(letter_dir, new_filename)
            shutil.copy(image_path, new_path)  # Copy and rename the image
            
            print(f"Saved {image_file} as {new_path}")
            
            # Close the image window
            img.close()
    
    print("Processing complete!")

# Run the categorization
categorize_images(source_dir, output_dir)

