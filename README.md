# Dynamic Connectivity with Rollbacks

This project implements a **Dynamic Connectivity algorithm using DSU (Disjoint Set Union) with rollback** and a **segment tree over time**, and demonstrates its application to **real-world circuit simulations**.

---

## Problem Description

You are given:  

- `n` nodes (0 to n-1)  
- A sequence of `q` queries:

1. **Add edge** between two nodes  
2. **Remove edge** between two nodes  
3. **Check connectivity** between two nodes  

Edges can appear and disappear multiple times.  

**Goal:** Efficiently answer all connectivity queries even when edges are dynamically added and removed.  

---

## Algorithm Used

- **Disjoint Set Union (DSU) with rollback** → allows undoing merges when edges are removed  
- **Segment tree over time** → organizes edge lifetimes efficiently  
- **Time Complexity:** `O((n + q) log q)`  

This combination ensures that each query sees exactly the edges active at that moment in time.

---

## Circuit Simulation Analogy

This algorithm can be visualized as a **“time-machine” for circuits**:

- **Nodes → junctions / terminals**  
- **Edges → wires / switches**  
- **Add edge → close switch**  
- **Remove edge → open switch**  
- **Connectivity query → check if electricity flows between junctions**  

It allows simulating circuits **over time**, checking flow **at any moment**, and undoing changes dynamically.

---

## Example Problem Set

Suppose we have **5 junctions** (0 to 4) and the following queries:
add 0 1
add 1 2
check 0 2
remove 1 2
check 0 2
add 2 3
check 0 3


### Step-by-Step Simulation:

1. **add 0 1** → Close switch 0-1  
   - Connected groups: {0,1}, {2}, {3}, {4}  
2. **add 1 2** → Close switch 1-2  
   - Connected groups: {0,1,2}, {3}, {4}  
3. **check 0 2** → Are 0 & 2 connected?  
    Yes → **Output: YES**  
4. **remove 1 2** → Open switch 1-2  
   - Rollback merge → Connected groups: {0,1}, {2}, {3}, {4}  
5. **check 0 2** → Are 0 & 2 connected?  
    No → **Output: NO**  
6. **add 2 3** → Close switch 2-3  
   - Connected groups: {0,1}, {2,3}, {4}  
7. **check 0 3** → Are 0 & 3 connected?  
    No → **Output: NO**  

### Outputs:
YES
NO
NO


---

## Files

- `main.cpp` → Implementation of DSU with rollback + segment tree  
- `.gitignore` → Ignore compiled files  
- `README.md` → Project description  

---

## Optional Enhancements to beat me

- Add **weighted edges** → simulate resistance, max current, or voltage drop  
- Visualize the network using a **graph or circuit diagram**  
- Extend to **large-scale dynamic networks** (smart grids, traffic systems)  
- Add **unit tests** for various dynamic scenarios  





