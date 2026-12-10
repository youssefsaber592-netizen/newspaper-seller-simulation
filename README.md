# Newspaper Seller Simulation

Monte Carlo simulation of the **Newspaper Seller (newsvendor) problem**, solved three ways: a C++ program, an Excel model with live formulas, and an interactive web dashboard. Final lab project for *Modeling & Simulation* (3rd level).

**[Open the live dashboard](https://youssefsaber592-netizen.github.io/newspaper-seller-simulation/Newspaper_Seller_Project%20%281%29/Newspaper_Dashboard.html)**

## Files

All project files are in the [`Newspaper_Seller_Project (1)`](Newspaper_Seller_Project%20%281%29) folder.

| File | Description |
|---|---|
| [`newspaper.cpp`](Newspaper_Seller_Project%20%281%29/newspaper.cpp) | C++ Monte Carlo simulation |
| [`Newspaper_Seller.xlsx`](Newspaper_Seller_Project%20%281%29/Newspaper_Seller.xlsx) | Excel model with live formulas and a dashboard |
| [`Newspaper_Dashboard.html`](Newspaper_Seller_Project%20%281%29/Newspaper_Dashboard.html) | Interactive dashboard (single file, no install) |
| [`Newspaper_Seller_Report.docx`](Newspaper_Seller_Project%20%281%29/Newspaper_Seller_Report.docx) | Full project report |

## The problem

A newspaper seller must decide **how many papers (X) to buy each morning**, before he knows the demand. Too few and he loses sales; too many and the leftovers are only worth scrap value. The goal is the X that maximizes the expected daily profit `Z(X, d)`.

| Symbol | Meaning | Value |
|---|---|---|
| P | Selling price | 60 cent |
| C | Purchase cost | 30 cent |
| S | Scrap value | 5 cent |
| X | Papers bought (decision) | 40, 50, ..., 100 |
| d | Daily demand (random) | 40, 50, ..., 100 |

```
Z(X, d) = P·min(X, d) + S·max(X − d, 0) − C·X
```

Each day is Good (35%), Fair (45%) or Poor (20%), and each type has its own demand distribution.

> **Assumption:** the assignment gives the day-type probabilities but not the demand probabilities per type. The classic textbook table is used (constant `PMF` in `newspaper.cpp`). Change it there, or in the yellow cells of the Excel `Inputs` sheet, if your instructor provides another one.

## Result

**Buy 60 newspapers per day, expected profit $15.64 per day.**

| X | Exact E[Z] | Simulated mean | 95% CI |
|---|---|---|---|
| 40 | 12.00 | 12.00 | [12.00, 12.00] |
| 50 | 14.21 | 14.21 | [14.20, 14.22] |
| **60** | **15.64** | **15.64** | **[15.62, 15.65]** |
| 70 | 15.61 | 15.60 | [15.58, 15.63] |
| 80 | 14.57 | 14.57 | [14.54, 14.60] |
| 90 | 12.59 | 12.59 | [12.56, 12.63] |
| 100 | 10.23 | 10.23 | [10.19, 10.27] |

- The simulation matches the exact solution to within $0.01.
- The critical ratio `(P − C) / (P − S) = 0.545` confirms X = 60 analytically.
- X = 60 beats X = 70 by about 3 cents per day (paired 95% CI [0.020, 0.044]), and is less risky.
- If the day type were known before ordering (80 / 60 / 50 for Good / Fair / Poor), expected profit rises to $16.59 per day.
- Sensitivity: if the cost drops below about 29.7 cents, the best order becomes 70.

## How it works

1. Build the cumulative distribution of the day type and the demand cdf of each type.
2. Draw two random numbers per day: R1 selects the day type, R2 selects the demand (inverse transform).
3. Test every order quantity on the **same** simulated days (common random numbers), 10,000 replications of 20 days.
4. Compute mean, standard deviation, 95% confidence interval, days with demand above X, and average unsold papers.
5. Validate against the exact expected profit and pick the X with the highest mean.

## Run it

### C++

```bash
git clone https://github.com/youssefsaber592-netizen/newspaper-seller-simulation.git
cd newspaper-seller-simulation/"Newspaper_Seller_Project (1)"
g++ -std=c++11 -O2 newspaper.cpp -o newspaper
./newspaper            # Windows: newspaper.exe
```

Prints the cdf tables, a 20-day sample run, the comparison table and the decision, and writes `results.csv`. The random seed is fixed (`2026`), so results are reproducible. Works with g++, clang and Visual Studio (use Ctrl+F5 to keep the console open).

### Excel

Download `Newspaper_Seller.xlsx` and open it in Excel. Yellow cells on the `Inputs` sheet are editable and everything else recalculates.

| Sheet | Purpose |
|---|---|
| Inputs | Prices, probabilities, demand pmf and cdf |
| Simulation | 1,000 simulated days and the profit of every X |
| Analytical | Exact expected profit and critical ratio |
| Dashboard | Summary table and charts |

### Interactive dashboard

Use the **live dashboard** link at the top, or download `Newspaper_Dashboard.html` and open it in any browser (no install, no internet needed). Move the price sliders, click a bar to choose X, then simulate day by day or 1,000 days at once.

## Team

| Name | Class | ID |
|---|---|---|
|  |  |  |
