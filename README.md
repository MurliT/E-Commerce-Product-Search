# E-Commerce Product Search and Ranking System (DSA & ML Powered)

📌 **Overview**

The **E-Commerce Product Search and Ranking System** is a 100% local, DSA-focused e-commerce search application designed to demonstrate how Data Structures, Algorithms, and Machine Learning can be used to build a fast product search, ranking, and personalization system.

The project combines a modern React-based web user interface with a native C++ search and ranking engine. All product data and images are stored locally, allowing the complete system to run on a laptop without requiring any external databases or cloud services.

---

## 🎯 Objectives

- Provide fast, sub-millisecond product keyword search.
- Provide real-time autocomplete suggestions using a Trie.
- Support category, price range, rating, and availability filtering.
- Rank products using a multi-factor relevance-based ranking engine.
- Demonstrate practical, real-world application of Data Structures & Algorithms.
- Use K-Means Machine Learning for user behavior clustering and personalized recommendations.
- Measure the execution runtime of major C++ DSA operations in microseconds ($\mu s$).

---

## 🧩 Core DSA Components

| Component | Data Structure | Purpose |
| :--- | :--- | :--- |
| **Autocomplete** | Trie | Product-name and tag prefix search |
| **Keyword Search** | Inverted Index | Fast, term-frequency based keyword search |
| **Product Lookup** | Custom HashMap | $O(1)$ average direct Product ID lookup, cart, and wishlist management |
| **Price Filtering** | Binary Search Tree (BST) | Sub-tree range filtering ($P_{min} \le Price \le P_{max}$) |
| **Best Match Ranking** | Ranking Engine | Multi-factor composite relevance calculation |
| **Popular / Top-K** | Max-Heap / Priority Queue | $O(K \log N)$ extraction of top-rated and popular products |
| **Similarity Search** | Graph + BFS | Item-to-item similarity recommendations via category/tag adjacency |
| **Sorting Engine** | MergeSort & QuickSort | Custom $O(N \log N)$ sorting algorithms for price, rating, and relevance |

---

## 🤖 Machine Learning (K-Means)

The project incorporates **K-Means Clustering** as its Machine Learning component for user behavior analysis and personalization. K-Means does not replace the core DSA search or ranking algorithms.

### Behavior & Personalization Workflow:

```text
User Search / Viewed Products
            │
            ▼
     User Behavior Tracking
            │
            ▼
      K-Means Model
            │
            ▼
   User / Product Clusters
            │
            ▼
 Personalized Recommendations
```

For example, a user who frequently views or interacts with gaming products is assigned to a gaming-centric product cluster, receiving personalized product recommendations tailored to that cluster.

---

## 🔎 Search Pipeline

The end-to-end search execution flow:

```text
User Query Entry
       │
       ▼
1. Trie Autocomplete (O(L) Prefix Search)
       │
       ▼
2. Inverted Index (Term-Frequency Keyword Matching)
       │
       ▼
3. Candidate Selection
       │
       ▼
4. Custom HashMap Lookup (O(1) Data Retrieval)
       │
       ▼
5. Price BST Filter (Price Range Traversal)
       │
       ▼
6. Ranking Engine (Multi-Factor Composite Scoring)
       │
       ▼
7. Max-Heap / MergeSort / QuickSort (Top-K & Custom Ordering)
       │
       ▼
8. Ranked & Filtered Product Results
       │
       ▼
9. React Glassmorphic UI Display
```

### Example Execution Flow
When searching for `"mouse"`:
1. **Inverted Index** identifies product IDs containing the term `"mouse"`.
2. **Price BST** filters out products outside the selected price range.
3. **HashMap** retrieves product metadata in $O(1)$ time.
4. **Ranking Engine** calculates composite relevance scores.
5. **Sorter / Max-Heap** orders candidate results.
6. **React UI** displays the final ranked products alongside execution runtime metrics.

---

## 📊 Runtime Benchmarking

The application includes an active **DSA Runtime Benchmark Dashboard** displaying C++ execution timings measured in microseconds ($\mu s$) using high-resolution timers.

| Metric | Operation Measured |
| :--- | :--- |
| **Inverted Index** | Keyword tokenization and posting list traversal |
| **Price BST Filter** | Tree range query execution time |
| **HashMap Fetch** | Direct ID lookup time for candidates |
| **Ranking Engine** | Composite factor calculation duration |
| **Sorting / Sorter** | MergeSort / QuickSort / MaxHeap extraction timing |
| **Total Pipeline** | Complete end-to-end backend processing latency |

*Note: Execution times reflect actual runtime measurements on native hardware, subject to CPU load and cache performance.*

---

## 🛍️ Main Features

- **Search**:
  - Keyword and multi-keyword search powered by Inverted Index.
  - Real-time prefix autocomplete powered by Trie.
- **Filtering**:
  - Category filter (`Accessories`, `Electronics`, `Home Office`, `Wearables`, `All`).
  - Minimum and maximum price range inputs (BST query).
  - Minimum rating filter.
  - Combined filter support (Category + Price Range + Rating + Search Query).
- **Sorting & Ranking**:
  - ⚡ **Best Match** (Composite Ranking Engine).
  - ⭐ **Top Rated** (Rating descending with review count tie-breaker).
  - 🔥 **Popular (Heap)** (Max-Heap Top-K extraction).
  - **Price: Low to High** (QuickSort ascending).
  - **Price: High to Low** (QuickSort descending).
- **E-Commerce Operations**:
  - Product details modal with BFS similarity graph recommendations.
  - Shopping cart (custom HashMap backend).
  - Saved wishlist (custom HashMap backend).
  - Search history tracking and quick-re-search.
  - Personalized recommendations via K-Means clustering.

---

## 💾 Local-Only Design

This project is built to run 100% offline without cloud or external services:

- **Local Datasets**:
  - `data/products.json`
  - `data/reviews.json`
  - `data/cart.json`
  - `data/wishlist.json`
  - `data/search_history.json`
- **Local Media**:
  - All product images are served locally from `./images/`.
- **Zero External Dependencies**:
  - No Node.js runtime needed (React 18 UMD scripts run directly in browser).
  - Standalone compiled C++ REST server (`server.exe`).

---

## 🧠 Algorithmic Complexity

| Operation | Data Structure | Average Complexity | Worst Case Complexity |
| :--- | :--- | :--- | :--- |
| Product Lookup | Custom HashMap | $O(1)$ | $O(N)$ |
| Autocomplete Suggestions | Trie | $O(L + K)$ | $O(L + K)$ |
| Keyword Search | Inverted Index | $O(W \cdot D)$ | $O(W \cdot D)$ |
| Price Range Query | Price BST | $O(\log N + M)$ | $O(N)$ |
| Top-K Retrieval | Max-Heap | $O(K \log N)$ | $O(N \log K)$ |
| List Sorting | MergeSort / QuickSort | $O(N \log N)$ | $O(N \log N)$ / $O(N^2)$ |
| Graph Similarity | Graph BFS | $O(V + E)$ | $O(V + E)$ |
| Personalization | K-Means | $O(I \cdot K \cdot N \cdot D)$ | $O(I \cdot K \cdot N \cdot D)$ |

*Where $N$ = product count, $K$ = top-K count, $L$ = prefix length, $M$ = matched range count, $V$ = vertices, $E$ = edges, $W$ = query words, $D$ = document postings.*

---

## ⚙️ Technology Stack & Requirements

- **Frontend**: React 18 (UMD standalone), Vanilla JavaScript (ES6+), Modern Vanilla CSS.
- **Backend**: Native C++17 (`httplib.h`, `nlohmann/json.hpp`).
- **Data Structures**: Trie, Inverted Index, Custom HashMap, Price BST, Max-Heap, Adjacency Graph, MergeSort, QuickSort, K-Means Model.
- **Build System**: `build.bat` (Windows MinGW `g++`), `Makefile` (Linux/WSL).

*Strict Rule: No Node.js, Express.js, Cloud Databases, external image URLs, or Third-Party DB Services.*

---

## 🏗️ Project Structure

```text
E-Commerce-Search-Ranking/
├── backend/
│   ├── include/          # C++ Headers (httplib.h, json.hpp, product.h, dsa_engine.h)
│   └── src/              # C++ Source (main.cpp, dsa_engine.cpp, storage_manager.cpp)
├── dsa/                  # C++ Data Structures & Algorithms
│   ├── bst.cpp / .h           # Binary Search Tree (Price Filter)
│   ├── graph.cpp / .h         # Similarity Graph & BFS
│   ├── hash_map.cpp / .h      # Separate Chaining HashMap
│   ├── heap.cpp / .h          # Max-Heap / Priority Queue
│   ├── inverted_index.cpp/.h # Full-Text Inverted Index
│   ├── kmeans.cpp / .h        # K-Means ML Model
│   ├── ranking.cpp / .h       # Multi-Factor Ranking Engine
│   ├── sorter.cpp / .h        # MergeSort & QuickSort
│   └── trie.cpp / .h          # Trie Autocomplete
├── data/                 # Local JSON Datasets
│   ├── products.json
│   ├── reviews.json
│   ├── cart.json
│   ├── wishlist.json
│   └── search_history.json
├── frontend/             # Standalone Offline Web UI
│   ├── index.html
│   ├── css/styles.css
│   ├── js/api.js
│   ├── js/app.js
│   └── lib/              # Local React & Babel Libraries
├── images/               # Local Product Image Assets
├── build.bat             # Windows Compilation Script
├── Makefile              # Linux / WSL Compilation Script
└── README.md             # Project Documentation
```

---

## 🚀 How to Run

### Windows (MinGW `g++`):
```cmd
build.bat
```

### Linux / WSL:
```bash
make
./server
```

Open your browser and navigate to:
```text
http://localhost:8080
```

---

## 🔬 Why DSA & ML Matter in E-Commerce

Rather than performing a full $O(N)$ linear scan across all database records for every search query:
1. **Trie** optimizes prefix autocomplete in $O(L)$ time.
2. **Inverted Index** eliminates scanning non-matching documents.
3. **HashMap** yields $O(1)$ product retrieval.
4. **BST** eliminates checking products outside price boundaries.
5. **Max-Heap** enables $O(K \log N)$ extraction without sorting the entire dataset.
6. **K-Means** provides personalized recommendations based on cluster vectors.

---

## 📄 Project Status

This project is fully functional as a local academic & portfolio DSA application featuring a professional e-commerce user interface and a native C++ search and ranking engine.
