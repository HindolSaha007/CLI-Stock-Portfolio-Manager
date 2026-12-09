# CLI-Stock-Portfolio-Manager

## Features & Uses

1. ### Add & Update Holdings ### : Log new stock purchases with name, share price, brokerage fee, sector/category, and quantity. If the stock already exists in your portfolio, the system automatically recalculates your weighted average price, sums up your total brokerage, and updates the total share count.
2. Persistent Binary Storage: Stores active holdings (Stocks list.bin), granular purchase logs (Stock_history.bin), and unique sector indexes (Sector.bin) locally on your machine so data persists between sessions.
3. Transaction History Lookup: View a chronological breakdown of every individual buy order placed for a specific stock, including buy price, quantity, and total trade value.
4. Concentration & Allocation Analytics:
	1. Single Stock / Sector Check: View the percentage weight of a specific stock or sector against your overall portfolio.
	2. Full Portfolio Breakdown: Generate ASCII progress bars showing the percentage allocation of every individual stock and every unique sector in your portfolio.
5. Input Validation: Guards against empty strings, purely numeric stock/sector names, and negative numbers for price, brokerage, or quantity.
