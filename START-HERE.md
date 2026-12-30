# Start here: Task 2, Rice Grading from a Tray Image

This is all you need for your certificate. `README.md` describes the full version. It is optional, for those who want to do more.

## Steps

1. **Look at the photo.** Open previews/RS-1041.jpg. It is a tray of rice. A program found 125 objects in it and wrote them into starter/data/expected/RS-1041_objects.csv.
2. **Read the list.** Write a C++ program that reads this file line by line. Save each object in a struct with its length, width and class.
3. **Count the classes.** Count how many objects are whole, broken, discoloured and so on. A std::map helps. You should find 80 whole and 21 broken grains.
4. **Find the broken percentage.** Broken percentage = broken / (whole + broken) x 100. The right answer is 20.8.
5. **Measure the whole grains.** Print the shortest, the longest and the average length of the whole grains.
6. **Explain your program.** In 5 to 8 sentences: how do you compile and start it, and is this rice good or not? Say why.

## What you submit

- One public GitHub link with the C++ code, the printed result and a README

Write this title at the top of your work: **Task 2: Rice Grading from a Tray Image**

Paste one link that opens without signing in into Task 2 on your Torodo dashboard. More links go into the note for your reviewer.

## What your reviewer looks for

- The counts are right: 80 whole and 21 broken.
- The broken percentage is 20.8.
- The README says how to compile and start it.
