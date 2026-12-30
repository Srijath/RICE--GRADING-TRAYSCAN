# Task 2: Rice Grading from a Tray Image

> **For your certificate you only need the steps in START-HERE.md.** This file describes the full version. It is optional.

**Field:** C++ Programming · **Level:** Foundation · **Time:** about 12 hours
**Organisation:** Tandula Machine Works (fictional), Raipur, Chhattisgarh

> Data notice: all data is synthetic and created for Torodo. Tandula Machine Works, TrayScan, the rice varieties, samples and operators are made up. The tray photos were drawn by a program, not taken with a camera.

---

## The situation

Tandula Machine Works (fictional) is a 40-person company in Raipur that builds optical rice sorters and lab equipment for rice mills. One of its lab products is **TrayScan**. A technician spreads about 100 rice grains on a matte blue tray, a camera takes one top-down photo, and the software grades the sample: how many grains are whole, how many are broken, how many are yellowed, and whether there are stones or unhusked paddy in it. Mills use the broken percentage when they agree a price, so the numbers must be exact and repeatable.

An engineer wrote a quick C++ prototype before she moved to the sorter team. It does not even open the real photos. Parts of it also give wrong answers on big grains and crash on big photos, and the grading itself was never written. The lab head has now approved exact rules in `docs/GRADING-SPEC.md`.

**Your job:** fix the prototype, write the grading, prove it with tests, and grade three sample trays.

## What is in this kit

Copy everything inside `starter/` (including the hidden `.github` folder and the `.gitattributes` file) into a new public GitHub repository. That is your project.

| Path | What it is |
| --- | --- |
| `starter/docs/GRADING-SPEC.md` | The approved rules G1 to G8. **Read this first.** When the code and the spec disagree, the spec wins. |
| `starter/CMakeLists.txt` | Build file (C++20). Builds the library, the `trayscan` tool and six test programs. Nothing to change. |
| `starter/.gitattributes` | Tells Git to keep the photos and output files byte-for-byte the same on every computer. Keep it. |
| `starter/.github/workflows/ci.yml` | GitHub Actions: builds, runs every test, grades the three trays and prints fingerprints of the provided test files on every push. |
| `starter/include/trayscan/*.hpp` | The public interface. Do not change the function signatures. You may add private helpers in the `.cpp` files. |
| `starter/src/image.cpp` | Reads PPM photos. Fails on every real TrayScan photo. Find out why. |
| `starter/src/components.cpp` | Finds connected components. Two problems: one gives wrong counts, one crashes. |
| `starter/src/measure.cpp` | Measures each component. Two problems: one shows up only on bigger objects, one only on grains that lie at an angle. |
| `starter/src/grade.cpp` | `load_varieties` and `class_name` work. `classify`, `cluster_estimate`, `summarise` and `summary_line` are empty. You write them. |
| `starter/src/cli.cpp` | The command-line tool. Complete. |
| `starter/tests/tinytest.hpp` | A small test helper (`TEST`, `CHECK`, `CHECK_EQ`, `CHECK_NEAR`, `CHECK_THROWS`). Complete. |
| `starter/tests/test_image.cpp`, `test_components.cpp`, `test_measure.cpp`, `test_grade.cpp`, `test_trays.cpp` | 33 provided tests. Most fail at the start. Do not change these files. |
| `starter/tests/test_mine.cpp` | Your own tests go here (at least five). |
| `starter/data/trays/RS-1041.ppm`, `RS-1042.ppm`, `RS-1043.ppm` | Three tray photos, 480 x 360 pixels, binary PPM. One variety each. |
| `starter/data/varieties.csv` | `code,name,avg_whole_length_mm,whole_area_mm2` for the three rice varieties. |
| `starter/data/expected/RS-1041_summary.txt`, `RS-1041_objects.csv` | The correct output for tray RS-1041. A worked example for you to compare against. |
| `previews/RS-1041.jpg` … `RS-1043.jpg` | JPEG copies of the photos so you can look at them. Your program reads the `.ppm` files, not these. |

## What you need (all free)

- A C++20 compiler: GCC 10 or newer (on Windows, MSYS2 UCRT64 gives you GCC), Clang 12 or newer, or Visual Studio Community 2022.
- CMake 3.16 or newer.
- Git and a free GitHub account.
- Optional: VS Code, and GIMP or IrfanView if you want to open `.ppm` files directly.

Build and test from the project folder:

```
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

With Visual Studio, add `--config Release` to the build line and `-C Release` to the `ctest` line.

Grade a tray:

```
./build/trayscan data/trays/RS-1041.ppm data/varieties.csv output
```

## Steps

1. **Set up.** Create a public GitHub repository, copy in the contents of `starter/`, build, and run the tests once. Write down which tests fail. One test program crashes; note which one.
2. **Read the spec.** Read `docs/GRADING-SPEC.md` from top to bottom. Open `data/trays/RS-1041.ppm` in a plain text editor and look at the first four lines only.
3. **Fix the reader (G1).** Make `parse_ppm` skip comments anywhere in the header and keep their text in `img.comments`. Pixel bytes after the header must be read as they are. `test_image` should pass.
4. **Fix the labelling (G2, G3).** Make components join at corners. Then make the labelling work on a 1500 x 1500 photo without crashing. Ask yourself why the current code crashes, and what to use instead of recursion. `test_components` should pass.
5. **Fix the measurements (G4).** Find why the mean colour is wrong on a 600-pixel blob, and replace the bounding-box length with the second-moments method from the spec. `test_measure` should pass.
6. **Write the grading (G5 to G8).** Write `classify`, `cluster_estimate`, `summarise` and `summary_line`. Follow the order of G5 exactly. `test_grade` and `test_trays` should pass.
7. **Write your own tests.** Add at least five tests to `tests/test_mine.cpp`. For each one, work out the expected numbers by hand and show the working in a comment.
8. **Grade all three trays.** Run `trayscan` on RS-1041, RS-1042 and RS-1043 with the output folder `output`. Check RS-1041 against `data/expected/` (both files must match exactly) and RS-1042 against the line in the self-check below. Commit the `output/` folder.
9. **Write `NOTES.md`** (under 400 words): for every bug you fixed in the starter code, say what went wrong, why it went wrong, and how you fixed it. End with one sentence on what you would test next.

## Deliverables

One public GitHub repository containing:

- your fixed and completed code, with all provided tests passing and a green **tests** workflow run on the latest commit;
- `tests/test_mine.cpp` with at least five of your own tests;
- `output/` with `RS-1041_summary.txt`, `RS-1042_summary.txt`, `RS-1043_summary.txt` and the three `_objects.csv` files;
- `NOTES.md`.

## How to submit

Submit **one link**: your public GitHub repository, for example `https://github.com/your-name/trayscan`. Open it in a private (incognito) browser window to check that it opens without signing in. Paste it into the Task 2 box on your Torodo dashboard. Do not upload files anywhere; Torodo only takes links.

## Acceptance criteria (what the reviewer checks)

1. The repository is public and the latest commit on the default branch has a green **tests** workflow run.
2. The provided test files are unchanged: the fingerprints printed in the workflow log match the reviewer's list.
3. `output/RS-1043_summary.txt`, and the RS-1043 line in the workflow log, match the reviewer's answer exactly.
4. `tests/test_mine.cpp` has at least five real tests, each with a hand-worked comment, and they pass.
5. `NOTES.md` explains at least four of the five bugs planted in `image.cpp`, `components.cpp` and `measure.cpp`, each with its cause and fix.
6. The labelling does not use recursion (checked by reading `components.cpp`).

## Check yourself before you submit

- Does `trayscan` print exactly `sample=RS-1042 variety=LGR-XL whole=62 broken=27 broken_pct=30.3 discoloured=4 foreign=3 clusters=2 cluster_grains=4 dust=7 edge=6` for RS-1042?
- Is your `output/RS-1041_objects.csv` byte-for-byte the same as `data/expected/RS-1041_objects.csv`? (`git diff --no-index` or `fc /b` will tell you.)
- What is the largest value a `std::uint16_t` can hold, and how many white pixels does it take to pass it?
- Why did the old labelling crash only on big regions, and how deep would the recursion go on a 1500 x 1500 white photo?
- A grain lies at 45 degrees. Why does its bounding box make it look shorter than it is?
- If a dark stone touches the edge of the photo, which class does it get, and why?
