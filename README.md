# RupeeSense — The Art of Money

A dashboard styled after the provided reference. Responsive static site with transaction entry, totals, category spending and browser-local persistence.


## Languages
- **C**: financial core in `src/finance.c` (balance, expenses, forecast, savings rate, budget remaining, transaction net). It is WebAssembly-ready.
- HTML/CSS/JavaScript: browser presentation and local-storage persistence.

## Run locally
Open `index.html` in a browser. For a local web server, run `python -m http.server 8000` from the folder and visit http://localhost:8000.

## Deploy to GitHub + Vercel
1. Upload the entire project folder to a GitHub repository.
2. Import that repo in Vercel.
3. Framework preset: **Other**; build command empty; output directory `.`.
4. Deploy.

## Backend note (important)
Vercel's static deployment does not execute C server code. This version includes the financial calculation core in C, while the front-end currently performs equivalent calculations in JavaScript so the dashboard works immediately on Vercel. The C file is prepared for a WebAssembly build; compiling it to WASM and connecting it to the browser is the next step if you need the C calculations to run in production. This project does not yet include a persistent server/database backend; transactions are saved in the user's browser localStorage.
