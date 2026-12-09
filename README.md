# 📈 CLI Stock Portfolio Manager (C++)

A lightweight, command-line **Stock Portfolio Manager** written in C++. It allows retail investors to log share purchases, track transaction history, calculate weighted average buy prices, and visualize portfolio concentration by stock and sector using binary file storage.

---

##  Features & Uses

* **Add & Update Holdings:** Log new stock purchases with name, share price, brokerage fee, sector/category, and quantity. If the stock already exists in your portfolio, the system automatically recalculates your **weighted average price**, sums up your total brokerage, and updates the total share count.
* **Persistent Binary Storage:** Stores active holdings (`Stocks list.bin`), granular purchase logs (`Stock_history.bin`), and unique sector indexes (`Sector.bin`) locally on your machine so data persists between sessions.
* **Transaction History Lookup:** View a chronological breakdown of every individual buy order placed for a specific stock, including buy price, quantity, and total trade value.
* **Concentration & Allocation Analytics:**
  * **Single Stock / Sector Check:** View the percentage weight of a specific stock or sector against your overall portfolio.
  * **Full Portfolio Breakdown:** Generate ASCII progress bars showing the percentage allocation of every individual stock and every unique sector in your portfolio.
* **Input Validation:** Guards against empty strings, purely numeric stock/sector names, and negative numbers for price, brokerage, or quantity.

---

## Getting Started

### Prerequisites
* A C++ compiler supporting C++11 or later (`g++`, `clang++`, or MSVC).
* A terminal that supports **ANSI escape codes** for colored output (Linux/macOS terminals, Windows Terminal, or VS Code integrated terminal).

### Compilation & Execution
1. **Clone the repository** (or save the source code as `portfolio_manager.cpp`):
   ```bash
   git clone https://github.com
   cd cli-portfolio-manager
   ```

2. **Compile the code:**
   ```bash
   g++ -o portfolio_manager portfolio_manager.cpp
   ```

3. **Run the application:**
   * **Linux/macOS:** `./portfolio_manager`
   * **Windows:** `portfolio_manager.exe`

---

## Menu Options

| Option | Action | Description |
| :--- | :--- | :--- |
| **1** | **Add Stocks** | View instructions or log a new share purchase into the database. |
| **2** | **Display all Stocks** | Lists all current holdings with weighted average price, total brokerage, sector, and quantity. |
| **3** | **Show details of a Stock** | Displays every historical purchase entry for a specific stock. |
| **4** | **Check percentage of a stock** | Calculates and visualizes a single stock's weight vs. the rest of the portfolio. |
| **5** | **Check percentage of a sector** | Calculates and visualizes a single sector's weight vs. the rest of the portfolio. |
| **6** | **Check total percentage of each stock** | Displays allocation bars for every stock in the portfolio. |
| **7** | **Check total percentage of each sector** | Deduplicates sectors and displays allocation bars for each sector. |
| **8** | **Exit process** | Closes the application. |

---

## File Structure

When executed, the program automatically generates and manages three binary files in the working directory:

* `Stocks list.bin` — Stores aggregated `Portfolio` records (current holdings and average prices).
* `Stock_history.bin` — Stores append-only `history` records for every transaction.
* `Sector.bin` — Temporary lookup file generated when sorting unique sectors for percentage breakdowns.

---

## Known Limitations

* **Buy-Only Tracking (No Sell/Delete):** Currently, the system only supports adding/buying shares. There is no functionality to sell shares, reduce quantities, edit past mistakes, or delete a stock from the portfolio.
* **Case-Sensitive String Matching:** Stock names and sectors are matched using `strcmp()`. Entries like `"TCS"` and `"tcs"` or `"Banking"` and `"banking"` are treated as completely separate entities.
* **Strict Character Limits:** Stock names are capped at **20 characters** (`char[21]`) and sector names at **30 characters** (`char[31]`). Longer inputs will be truncated.
* **Brokerage Excluded from Concentration Math:** While brokerage fees are recorded in `Stocks list.bin`, portfolio percentage calculations (`price * qty`) rely on `Stock_history.bin` and do not factor brokerage fees into total invested capital.
* **No Live Market Prices / P&L:** Calculations are strictly based on historical purchase cost (cost basis). It does not fetch live market prices or calculate unrealized profit/loss.
* **Menu Input Sensitivity:** Entering a non-numeric character (e.g., a letter) at the main menu prompt (`cin >> ch1`) will cause `cin` to enter a fail state and trigger an infinite loop.
* **Division by Zero Risk:** If all entries have a quantity or price of `0`, calculating concentration percentages (`st_total / total`) will result in a division-by-zero (`NaN`) output.

---
