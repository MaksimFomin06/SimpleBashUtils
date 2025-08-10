#!/bin/bash

echo -e "Line 1\nLine 2\nLine 3" > test1.txt
echo -e "\n\nLine 1\n\n\nLine 2\n" > test2.txt
echo -e "Tab\tHere\nControl^A\001\nDEL\177" > test3.txt
touch empty.txt

test_files=("test1.txt" "test2.txt" "test3.txt" "empty.txt")
RED='\033[0;31m'
GREEN='\033[0;32m'
NC='\033[0m'
flags=("-b" "-e" "-n" "-s" "-t" "-v" "-E" "-T" "--number-nonblank" "--number" "--squeeze-blank" \
       "-be" "-bn" "-bs" "-bt" "-bv" "-en" "-es" "-et" "-ev" "-ns" "-nt" "-nv" "-st" "-sv" "-tv" \
       "-ben" "-best" "-bens" "-bent" "-benv" "-enst" "-entv" "-nstv" "-benstv" "-benstvET")

echo "Tests without flags"
for file in "${test_files[@]}"; do
    ./s21_cat "$file" > s21_cat_output.txt
    cat "$file" > cat_output.txt
    
    if diff -q s21_cat_output.txt cat_output.txt > /dev/null; then
        echo -e "${GREEN}PASS${NC}: $file"
    else
        echo -e "${RED}FAIL${NC}: $file"
    fi
done

echo -e "\nTests with flags"
for flag in "${flags[@]}"; do
    for file in "${test_files[@]}"; do
        ./s21_cat $flag "$file" > s21_cat_output.txt 2>&1
        cat $flag "$file" > cat_output.txt 2>&1
        
        if diff -q s21_cat_output.txt cat_output.txt > /dev/null; then
            echo -e "${GREEN}PASS${NC}: $flag $file"
        else
            echo -e "${RED}FAIL${NC}: $flag $file"
            echo "Differences:"
            diff s21_cat_output.txt cat_output.txt
        fi
    done
done

echo -e "\nTesting multi files..."
./s21_cat test1.txt test2.txt test3.txt > s21_cat_output.txt
cat test1.txt test2.txt test3.txt > cat_output.txt

if diff -q s21_cat_output.txt cat_output.txt > /dev/null; then
    echo -e "${GREEN}PASS${NC}: multiple files"
else
    echo -e "${RED}FAIL${NC}: multiple files"
fi

echo -e "\nTesting flags with multi files..."
./s21_cat -bens test1.txt test2.txt test3.txt > s21_cat_output.txt
cat -bens test1.txt test2.txt test3.txt > cat_output.txt

if diff -q s21_cat_output.txt cat_output.txt > /dev/null; then
    echo -e "${GREEN}PASS${NC}: -bens multiple files"
else
    echo -e "${RED}FAIL${NC}: -bens multiple files"
fi

rm -f test1.txt test2.txt test3.txt empty.txt
rm -f s21_cat_output.txt cat_output.txt
