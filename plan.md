## Plan: Balatro Bot Implementation

Set up a robust C++ environment to interact with the BalatroBot JSON-RPC API, handle internal game state and score computations, and run swappable AI routines for testing.

**Steps**
1. **Network Layer Setup (*Phase 1: Connectivity*)**
   - Integrate an HTTP networking library (`cpr` or `libcurl` directly) to make synchronous POST requests to `http://127.0.0.1:12346`.
   - Wrap the network calls in a basic JSON-RPC 2.0 client that formats the `{ "jsonrpc": "2.0", "method": "...", "params": {...}, "id": 1 }` payload and parses the `result`/`error` response using `nlohmann/json`.

2. **API Wrapper Design (*Phase 2: Game Actions*)**
   - Create a `BalatroApi` class wrapping all API endpoints (`gamestate`, `play`, `discard`, `buy`, `select`, etc.).
   - Have the wrapper automatically unpack the `GameState` response into the C++ schemas already built (`gamestate.h`), handling custom `ApiException` mapping (`error.h`).

3. **Internal Computation Engine (*Phase 3: Simulation & Math*)**
   - Implement a `HandEvaluator` to identify standard poker hands out of a given set of `Card`s.
   - Implement a `ScoreCalculator` that computes expected chips and mult by simulating card effects, Joker abilities, and held-in-hand effects (which requires simulating the specific order of activation).

4. **Bot State Machine (*Phase 4: Bot Life Cycle*)**
   - Create a base `Bot` interface with a main loop: fetch `gamestate` -> check `state` enum (`SELECTING_HAND`, `SHOP`, etc.) -> dispatch to a virtual method (e.g., `virtual Action make_play(...)`).
   - Implement a `RandomBot` or `GreedyBot` (plays highest poker hand available) to validate the pipeline.

5. **Logging & Sandbox Testing (*Phase 5: Evaluation*)**
   - Set up `spdlog` for structured logging (distinguish between network trace, game events, and bot decisions).
   - Create a `Runner` class that spins up a game (`start` API), runs a chosen `Bot` until `GAME_OVER`, and logs the final ante, score, and elapsed time to a metrics file for bot comparisons.

**Relevant files**
- `include/balatro_api.h` — Will house the JSON-RPC networking wrapper interface
- `src/balatro_api.cpp` — Implementation using cpr/curl
- `src/score_calculator.cpp` — Logic for simulating poker hand chips x mult
- `src/bot.h / src/bot.cpp` — Base bot state machine logic
- `schemas/gamestate.h` — Existing schema to be updated if needed to support internal updates safely

**Verification**
1. Compile with the chosen HTTP library and ensure a `health` check API call responds successfully.
2. Manually play 1 round via code: `start` -> `select` -> identify a simple hand -> `play`.
3. Compare the internal `ScoreCalculator` result against the actual game outcome to ensure math accuracy.

**Decisions**
- Use synchronous HTTP requests because the bot is a single-agent client driving a local server, dropping the complexity of async I/O.
- Isolate the API parsing (JSON schemas) from the bot decision logic for easier unit testing.

**Further Considerations**
1. Which C++ HTTP client do you prefer? (Option A: `cpr` (C++ Requests, very modern/Python-like) / Option B: `libcurl` directly (Standard but verbose) / Option C: Boost.Beast/Asio)
2. Do you want to build a perfect scoring simulator (which is highly complex due to Joker interactions), or rely entirely on greedy heuristics at first?