# THIS SCRIPT WAS WRITTEN BY GROK AI BECAUSE I WANTED TO FOCUS ON THE GAME ITSELF

import zipfile
import tempfile
import os
import re
import sys
from PIL import Image, ImageDraw

def extract_and_get_sorted_images(zip_path, temp_dir):
    """Extract zip to temp dir and return sorted list of image paths."""
    with zipfile.ZipFile(zip_path, 'r') as zip_ref:
        zip_ref.extractall(temp_dir)
    
    # Find all sprite_[number].png files
    files = [f for f in os.listdir(temp_dir) if re.match(r'sprite_\d+\.png', f)]
    
    # Sort by number in filename
    def extract_number(filename):
        match = re.search(r'sprite_(\d+)\.png', filename)
        return int(match.group(1)) if match else float('inf')
    
    sorted_files = sorted(files, key=extract_number)
    return [os.path.join(temp_dir, f) for f in sorted_files]

def create_empty_sprite(size=(32, 32)):
    """Create a blank 32x32 white image."""
    img = Image.new('RGBA', size, (255, 255, 255, 0))  # Transparent white
    return img

def create_spritesheet(image_paths, sprite_size=(32, 32), sprites_per_row=8):
    """Create spritesheet with 6 images + 2 empties per row."""
    if not image_paths:
        return None
    
    num_images = len(image_paths)
    num_rows = (num_images + 5) // 6  # Ceiling division for full rows
    
    # Calculate total size
    row_width = sprites_per_row * sprite_size[0]
    row_height = sprite_size[1]
    total_width = row_width
    total_height = num_rows * row_height
    
    # Create blank spritesheet
    spritesheet = Image.new('RGBA', (total_width, total_height), (255, 255, 255, 0))
    
    image_idx = 0
    for row in range(num_rows):
        for col in range(sprites_per_row):
            if col < 6 and image_idx < num_images:
                # Paste image
                img_path = image_paths[image_idx]
                img = Image.open(img_path).resize(sprite_size)
                x = col * sprite_size[0]
                y = row * sprite_size[1]
                spritesheet.paste(img, (x, y))
                image_idx += 1
            elif col >= 6:
                # Paste empty sprite
                empty = create_empty_sprite(sprite_size)
                x = col * sprite_size[0]
                y = row * sprite_size[1]
                spritesheet.paste(empty, (x, y))
            # For col 0-5 after images are exhausted, leave empty (already blank)
    
    return spritesheet

def main(zip_path, output_path):
    with tempfile.TemporaryDirectory() as temp_dir:
        image_paths = extract_and_get_sorted_images(zip_path, temp_dir)
        spritesheet = create_spritesheet(image_paths)
        if spritesheet:
            spritesheet.save(output_path)
            print(f"Spritesheet saved to {output_path}")
        else:
            print("No images found in zip file.")

if __name__ == "__main__":
    if len(sys.argv) != 3:
        print("Usage: python script.py <input_zip> <output_png>")
        sys.exit(1)
    main(sys.argv[1], sys.argv[2])