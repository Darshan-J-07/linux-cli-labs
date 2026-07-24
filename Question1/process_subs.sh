#!/bin/bash

processed=0; dupes=0; backed=0
declare -A file_hashes

for file in submissions/*; do
    if [ -f "$file" ]; then
        ((processed++))
        hash=$(md5sum "$file" | awk '{print $1}') 2>> error.log
        
        if [[ -n "${file_hashes[$hash]}" ]]; then
            ((dupes++))
        else
            file_hashes[$hash]=1
            cp "$file" backup/ 2>> error.log
            ((backed++))
        fi
    fi
done

echo "Total files processed: $processed" > report.txt
echo "Duplicate files skipped: $dupes" >> report.txt
echo "Unique files backed up: $backed" >> report.txt