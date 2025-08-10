#!/bin/bash

echo -e "apple\nbanana\norange\nAPPLE\nBANANA\nORANGE" > test1.txt
echo -e "line 1\nline 2\nline 3\nLINE 1\nLINE 2" > test2.txt
echo -e "pattern\nnopattern\nanotherpattern\nhidden" > test3.txt
touch empty.txt
echo -e "apple\nbanana" > patterns.txt

test_files=("test1.txt" "test2.txt" "test3.txt" "empty.txt")
RED='\033[0;31m'
GREEN='\033[0;32m'
NC='\033[0m'

flags=("-i" "-v" "-c" "-l" "-n" "-h" "-s" "-o" "-e"\
       "-iv" "-ic" "-il" "-in" "-vc" "-vl" "-vn" \
       "-cl" "-cn" "-ln" "-ivc" "-ivl" "-ivn" "-cln" \
       "-e 'apple'" "-f patterns.txt" "--ignore-case" "--invert-match" \
       "--count" "--files-with-matches" "--line-number" "--no-filename" "--no-messages")

echo "Basic pattern matching tests"
for file in "${test_files[@]}"; do
    ./s21_grep "apple" "$file" > s21_grep_output.txt
    grep "apple" "$file" > grep_output.txt
    
    if diff -q s21_grep_output.txt grep_output.txt > /dev/null; then
        echo -e "${GREEN}PASS${NC}: basic pattern $file"
    else
        echo -e "${RED}FAIL${NC}: basic pattern $file"
    fi
done

echo -e "\nTests with single flags"
for flag in "${flags[@]}"; do
    for file in "${test_files[@]}"; do
        ./s21_grep $flag "patterns.txt" "$file" > s21_grep_output.txt 2>&1
        grep $flag "patterns.txt" "$file" > grep_output.txt 2>&1
        
        if diff -q s21_grep_output.txt grep_output.txt > /dev/null; then
            echo -e "${GREEN}PASS${NC}: $flag $file"
        else
            echo -e "${RED}FAIL${NC}: $flag $file"
            echo "Differences:"
            diff s21_grep_output.txt grep_output.txt
        fi
    done
done

echo -e "\nTesting multi files..."
./s21_grep "line" test1.txt test2.txt test3.txt > s21_grep_output.txt
grep "line" test1.txt test2.txt test3.txt > grep_output.txt

if diff -q s21_grep_output.txt grep_output.txt > /dev/null; then
    echo -e "${GREEN}PASS${NC}: multiple files basic pattern"
else
    echo -e "${RED}FAIL${NC}: multiple files basic pattern"
fi

echo -e "\nTesting flags with multi files..."
./s21_grep -ivn "apple" test1.txt test2.txt test3.txt > s21_grep_output.txt
grep -ivn "apple" test1.txt test2.txt test3.txt > grep_output.txt

if diff -q s21_grep_output.txt grep_output.txt > /dev/null; then
    echo -e "${GREEN}PASS${NC}: -ivn multiple files"
else
    echo -e "${RED}FAIL${NC}: -ivn multiple files"
fi

if diff -q s21_grep_output.txt grep_output.txt > /dev/null; then
    echo -e "${GREEN}PASS${NC}: -o flag with multiple matches"
else
    echo -e "${RED}FAIL${NC}: -o flag with multiple matches"
fi

echo -e "\nTesting -f flag..."
./s21_grep -f patterns.txt test1.txt > s21_grep_output.txt
grep -f patterns.txt test1.txt > grep_output.txt

if diff -q s21_grep_output.txt grep_output.txt > /dev/null; then
    echo -e "${GREEN}PASS${NC}: -f flag"
else
    echo -e "${RED}FAIL${NC}: -f flag"
fi

rm -f test1.txt test2.txt test3.txt empty.txt test_multiple.txt patterns.txt 
rm -f s21_grep_output.txt grep_output.txt