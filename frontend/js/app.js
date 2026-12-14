const { useState, useEffect, useRef } = React;

function App() {
  const [query, setQuery] = useState('');
  const [suggestions, setSuggestions] = useState([]);
  const [showSuggestions, setShowSuggestions] = useState(false);
  const [categories, setCategories] = useState(['All']);
  const [selectedCategory, setSelectedCategory] = useState('All');
  const [minPrice, setMinPrice] = useState(0);
  const [maxPrice, setMaxPrice] = useState(3000);
  const [minRating, setMinRating] = useState(0);
  const [sortBy, setSortBy] = useState('relevance');
  const [page, setPage] = useState(1);

  const [searchResult, setSearchResult] = useState({ products: [], totalCount: 0, totalPages: 1, metrics: {} });
  const [topKProducts, setTopKProducts] = useState([]);
  const [trendingProducts, setTrendingProducts] = useState([]);
  const [cart, setCart] = useState({ items: [], totalAmount: 0, itemCount: 0 });
  const [wishlist, setWishlist] = useState({ products: [], wishlistIds: [] });
  const [history, setHistory] = useState([]);

  const [activeModal, setActiveModal] = useState(null); // 'cart', 'wishlist', 'history', 'detail', 'dashboard'
  const [selectedProduct, setSelectedProduct] = useState(null);
  const [recommendations, setRecommendations] = useState([]);
  const [showDashboard, setShowDashboard] = useState(true);

  // Initial Load
  useEffect(() => {
    loadCategories();
    loadCart();
    loadWishlist();
    loadHistory();
    loadTopK();
    loadTrending();
    doSearch();
  }, []);

  // Trigger search on filter/sort/page changes
  useEffect(() => {
    doSearch();
  }, [selectedCategory, minPrice, maxPrice, minRating, sortBy, page]);

  const loadCategories = async () => {
    try {
      const data = await API.fetchCategories();
      if (data.categories) setCategories(data.categories);
    } catch (err) { console.error(err); }
  };

  const loadCart = async () => {
    try {
      const data = await API.fetchCart();
      setCart(data);
    } catch (err) { console.error(err); }
  };

  const loadWishlist = async () => {
    try {
      const data = await API.fetchWishlist();
      setWishlist(data);
    } catch (err) { console.error(err); }
  };

  const loadHistory = async () => {
    try {
      const data = await API.fetchHistory();
      if (data.history) setHistory(data.history);
    } catch (err) { console.error(err); }
  };

  const loadTopK = async () => {
    try {
      const data = await API.fetchTopK(4);
      if (data.products) setTopKProducts(data.products);
    } catch (err) { console.error(err); }
  };

  const loadTrending = async () => {
    try {
      const data = await API.fetchTrending();
      if (data.products) setTrendingProducts(data.products);
    } catch (err) { console.error(err); }
  };

  const doSearch = async (overrideQuery = null) => {
    const q = overrideQuery !== null ? overrideQuery : query;
    try {
      const result = await API.searchProducts({
        query: q,
        category: selectedCategory,
        minPrice,
        maxPrice,
        minRating,
        sortBy,
        page
      });
      setSearchResult(result);
      if (q) API.addHistory(q).then(loadHistory);
    } catch (err) { console.error(err); }
  };

  // Autocomplete debouncer (Trie)
  const handleInputChange = async (e) => {
    const val = e.target.value;
    setQuery(val);
    if (val.trim().length > 0) {
      try {
        const res = await API.fetchAutocomplete(val);
        setSuggestions(res.suggestions || []);
        setShowSuggestions(true);
      } catch (err) { console.error(err); }
    } else {
      setSuggestions([]);
      setShowSuggestions(false);
    }
  };

  const selectSuggestion = (word) => {
    setQuery(word);
    setShowSuggestions(false);
    doSearch(word);
  };

  const handleProductClick = async (product) => {
    setSelectedProduct(product);
    setActiveModal('detail');
    try {
      const data = await API.fetchRecommendations(product.id);
      if (data.recommendations) setRecommendations(data.recommendations);
    } catch (err) { console.error(err); }
  };

  const handleAddToCart = async (productId, e) => {
    if (e) e.stopPropagation();
    await API.addToCart(productId, 1);
    loadCart();
  };

  const handleToggleWishlist = async (productId, e) => {
    if (e) e.stopPropagation();
    await API.toggleWishlist(productId);
    loadWishlist();
  };

  return (
    <div>
      {/* MAIN WHITE HEADER */}
      <header className="main-header">
        <div className="header-top">
          <div className="brand" onClick={() => { setQuery(''); setSelectedCategory('All'); setPage(1); doSearch(''); }}>
            <span className="brand-icon">⚡</span> DSA Kart <span className="brand-tag">FAST DSA</span>
          </div>

          {/* SEARCH BAR WITH TRIE AUTOCOMPLETE */}
          <div className="search-wrapper">
            <div className="search-input-group">
              <input
                type="text"
                className="search-input"
                placeholder="Search products, brands & categories (Trie & Inverted Index)..."
                value={query}
                onChange={handleInputChange}
                onKeyDown={(e) => e.key === 'Enter' && doSearch()}
                onFocus={() => query.trim() && setShowSuggestions(true)}
              />
              <button className="search-btn" onClick={() => doSearch()}>
                🔍 Search
              </button>
            </div>

            {/* Autocomplete Dropdown (Trie) */}
            {showSuggestions && suggestions.length > 0 && (
              <div className="autocomplete-dropdown">
                <div className="autocomplete-header">Trie Autocomplete Suggestions</div>
                {suggestions.map((s, idx) => (
                  <div key={idx} className="autocomplete-item" onClick={() => selectSuggestion(s)}>
                    <span>🔍 <strong>{s}</strong></span>
                    <span className="trie-tag">O(L) Trie Prefix</span>
                  </div>
                ))}
              </div>
            )}
          </div>

          <div className="nav-actions">
            <button className="nav-btn" onClick={() => setShowDashboard(!showDashboard)}>
              📈 Metrics
            </button>
            <button className="nav-btn" onClick={() => setActiveModal('history')}>
              🕒 History
            </button>
            <button className="nav-btn" onClick={() => setActiveModal('wishlist')}>
              ♡ Wishlist
              {wishlist.wishlistIds.length > 0 && <span className="badge-yellow">{wishlist.wishlistIds.length}</span>}
            </button>
            <button className="nav-btn nav-btn-primary" onClick={() => setActiveModal('cart')}>
              🛒 Cart
              {cart.itemCount > 0 && <span className="badge-yellow">{cart.itemCount}</span>}
            </button>
          </div>
        </div>

        {/* HORIZONTAL CATEGORY NAVIGATION BAR */}
        <div className="category-nav-bar">
          {categories.map((cat, i) => (
            <button
              key={i}
              className={`category-chip ${selectedCategory === cat ? 'active' : ''}`}
              onClick={() => { setSelectedCategory(cat); setPage(1); }}
            >
              <span>
                {cat === 'All' ? '⚡' : cat === 'Accessories' ? '🎧' : cat === 'Electronics' ? '💻' : cat === 'Home Office' ? '🪑' : '⌚'}
              </span>{' '}
              {cat}
            </button>
          ))}
        </div>
      </header>

      <div className="app-container">
        {/* COMPACT DSA SYSTEM PERFORMANCE MONITOR BANNER */}
        {showDashboard && (
          <div className="dashboard-banner">
            <div className="dashboard-title">
              <span style={{ fontSize: '1.2rem' }}>⚡</span>
              <div>
                <h4>&gt;_ System Performance Monitor [v3.1]</h4>
                <p>Native C++ execution metrics measured in microseconds (&mu;s)</p>
              </div>
            </div>

            <div className="metrics-grid">
              <div className="metric-pill">
                <span className="metric-label">INVERTED INDEX</span>
                <span className="metric-value">{searchResult.metrics.invertedIndexSearchUs || 0} &mu;s</span>
              </div>
              <div className="metric-pill">
                <span className="metric-label">PRICE BST FILTER</span>
                <span className="metric-value">{searchResult.metrics.bstPriceFilterUs || 0} &mu;s</span>
              </div>
              <div className="metric-pill">
                <span className="metric-label">HASHMAP FETCH</span>
                <span className="metric-value">{searchResult.metrics.hashMapLookupUs || 0} &mu;s</span>
              </div>
              <div className="metric-pill">
                <span className="metric-label">RANKING ENGINE</span>
                <span className="metric-value">{searchResult.metrics.compositeRankingUs || 0} &mu;s</span>
              </div>
              <div className="metric-pill">
                <span className="metric-label">SORTING SORTER</span>
                <span className="metric-value">{searchResult.metrics.sortAlgorithmUs || 0} &mu;s</span>
              </div>
              <div className="metric-pill metric-total-pill">
                <span className="metric-label">TOTAL PIPELINE</span>
                <span className="metric-value">{searchResult.metrics.totalPipelineUs || 0} &mu;s</span>
              </div>
            </div>
          </div>
        )}

        <div className="main-layout">
          {/* SIDEBAR FILTERS */}
          <aside className="sidebar">
            <div className="filter-header">
              <span>🎯 Filters</span>
              <button
                className="dsa-badge-info"
                style={{ cursor: 'pointer', border: 'none', background: 'transparent', color: 'var(--primary)' }}
                onClick={() => { setQuery(''); setSelectedCategory('All'); setMinPrice(0); setMaxPrice(3000); setMinRating(0); setSortBy('relevance'); setPage(1); doSearch(''); }}
              >
                Clear All
              </button>
            </div>

            <div className="filter-group">
              <label className="filter-title">
                Category <span className="dsa-badge-info">(O(1) HASH)</span>
              </label>
              <select
                className="form-select"
                value={selectedCategory}
                onChange={(e) => { setSelectedCategory(e.target.value); setPage(1); }}
              >
                {categories.map((c, i) => (
                  <option key={i} value={c}>{c === 'All' ? 'All Categories' : c}</option>
                ))}
              </select>
            </div>

            <div className="filter-group">
              <label className="filter-title">
                Price Range <span className="dsa-badge-info">BST</span>
              </label>
              <div className="price-range-inputs">
                <input
                  type="number"
                  className="form-input price-input"
                  placeholder="Min $"
                  value={minPrice === 0 ? '' : minPrice}
                  onChange={(e) => { const val = e.target.value; setMinPrice(val === '' ? 0 : Math.max(0, Number(val))); setPage(1); }}
                />
                <span style={{ color: 'var(--navy-light)' }}>-</span>
                <input
                  type="number"
                  className="form-input price-input"
                  placeholder="Max $"
                  value={maxPrice === 10000 || maxPrice === 3000 ? maxPrice : maxPrice}
                  onChange={(e) => { const val = e.target.value; setMaxPrice(val === '' ? 10000 : Math.max(0, Number(val))); setPage(1); }}
                />
              </div>
            </div>

            <div className="filter-group">
              <label className="filter-title">
                Minimum Rating
              </label>
              <select
                className="form-select"
                value={minRating}
                onChange={(e) => { setMinRating(Number(e.target.value)); setPage(1); }}
              >
                <option value={0}>All Ratings</option>
                <option value={4.0}>⭐ 4.0 &amp; Above</option>
                <option value={4.5}>⭐ 4.5 &amp; Above</option>
                <option value={4.8}>⭐ 4.8 &amp; Above</option>
              </select>
            </div>

            <div className="filter-group">
              <label className="filter-title">
                Active Algorithm
              </label>
              <div className="dsa-badge-accent" style={{ padding: '0.55rem', display: 'flex', justifyContent: 'space-between', alignItems: 'center' }}>
                <span>{searchResult.metrics.sortMethod || 'MergeSort'}</span>
              </div>
            </div>
          </aside>

          {/* CATALOG & RESULTS */}
          <main>
            {/* VISUAL RANKING SYSTEM TABS */}
            <div className="ranking-bar">
              <div className="ranking-tabs">
                <span className="ranking-label">Sort By:</span>
                <button
                  className={`ranking-tab ${sortBy === 'relevance' ? 'active' : ''}`}
                  onClick={() => { setSortBy('relevance'); setPage(1); }}
                >
                  ⚡ Best Match
                </button>
                <button
                  className={`ranking-tab ${sortBy === 'rating' ? 'active' : ''}`}
                  onClick={() => { setSortBy('rating'); setPage(1); }}
                >
                  ⭐ Top Rated
                </button>
                <button
                  className={`ranking-tab ${sortBy === 'popularity' ? 'active' : ''}`}
                  onClick={() => { setSortBy('popularity'); setPage(1); }}
                >
                  📈 Popular <span style={{ fontSize: '0.75rem', opacity: 0.75 }}>(Heap)</span>
                </button>
                <button
                  className={`ranking-tab ${sortBy === 'price_asc' ? 'active' : ''}`}
                  onClick={() => { setSortBy('price_asc'); setPage(1); }}
                >
                  Price: Low to High
                </button>
                <button
                  className={`ranking-tab ${sortBy === 'price_desc' ? 'active' : ''}`}
                  onClick={() => { setSortBy('price_desc'); setPage(1); }}
                >
                  Price: High to Low
                </button>
              </div>

              <div className="dsa-badge-info" style={{ whiteSpace: 'nowrap', padding: '0.35rem 0.75rem', borderRadius: 'var(--radius-md)' }}>
                {searchResult.totalCount} Products
              </div>
            </div>

            {/* PRODUCT GRID OR EMPTY STATE */}
            {searchResult.products.length === 0 ? (
              <div className="empty-state">
                <div className="empty-state-icon">🔍</div>
                <h3 className="empty-state-title">No products match your criteria</h3>
                <p className="empty-state-desc">Try adjusting your category, price range, rating filter, or search query.</p>
                <button
                  className="search-btn"
                  style={{ margin: '0 auto', borderRadius: 'var(--radius-md)' }}
                  onClick={() => { setQuery(''); setSelectedCategory('All'); setMinPrice(0); setMaxPrice(3000); setMinRating(0); setSortBy('relevance'); setPage(1); doSearch(''); }}
                >
                  Reset All Filters
                </button>
              </div>
            ) : (
              <div className="products-grid">
                {searchResult.products.map((p) => {
                  const isWish = wishlist.wishlistIds.includes(p.id);
                  return (
                    <div key={p.id} className="product-card" onClick={() => handleProductClick(p)}>
                      <div className="product-img-wrapper">
                        <img src={`/images/${p.image}`} alt={p.name} className="product-img" />
                        <div className="card-badges">
                          {p.popularity >= 90 && <span className="tag-badge tag-topk">TOP-K HEAP</span>}
                          {p.reviewCount >= 200 && <span className="tag-badge tag-trending">TRENDING</span>}
                        </div>
                        <button
                          className={`wishlist-btn ${isWish ? 'active' : ''}`}
                          onClick={(e) => handleToggleWishlist(p.id, e)}
                        >
                          ♡
                        </button>
                      </div>

                      <div className="product-info">
                        <div className="product-category">{p.category}</div>
                        <h4 className="product-name">{p.name}</h4>

                        {/* GREEN RATING BADGE */}
                        <div className="product-rating-row">
                          <span className="rating-badge-green">
                            ★ {p.rating.toFixed(1)}
                          </span>
                          <span className="rating-count">({p.reviewCount} reviews)</span>
                        </div>

                        <div className="product-dsa-tag">
                          ✓ Optimized sorting <span style={{ opacity: 0.8, fontSize: '0.65rem' }}>[DSA]</span>
                        </div>

                        <div className="product-footer">
                          <div className="product-price">${p.price.toFixed(2)}</div>
                          <button className="add-cart-btn" onClick={(e) => handleAddToCart(p.id, e)}>
                            🛒 Add
                          </button>
                        </div>
                      </div>
                    </div>
                  );
                })}
              </div>
            )}

            {/* PAGINATION */}
            {searchResult.totalPages > 1 && (
              <div className="pagination-wrapper">
                {Array.from({ length: searchResult.totalPages }, (_, i) => i + 1).map((pNum) => (
                  <button
                    key={pNum}
                    className={`page-btn ${page === pNum ? 'active' : ''}`}
                    onClick={() => setPage(pNum)}
                  >
                    {pNum}
                  </button>
                ))}
              </div>
            )}
          </main>
        </div>
      </div>

      {/* MODAL: PRODUCT DETAIL & GRAPH RECOMMENDATIONS */}
      {activeModal === 'detail' && selectedProduct && (
        <div className="modal-overlay" onClick={() => setActiveModal(null)}>
          <div className="modal-content" onClick={(e) => e.stopPropagation()}>
            <button className="modal-close" onClick={() => setActiveModal(null)}>✕</button>

            <div className="detail-grid">
              <img src={`/images/${selectedProduct.image}`} alt={selectedProduct.name} className="detail-img" />
              <div>
                <span className="dsa-badge-info">{selectedProduct.category}</span>
                <h2 style={{ fontSize: '1.4rem', fontWeight: '800', margin: '0.5rem 0', color: 'var(--navy-dark)' }}>{selectedProduct.name}</h2>

                <div className="product-rating-row" style={{ margin: '0.75rem 0' }}>
                  <span className="rating-badge-green" style={{ fontSize: '0.85rem', padding: '0.2rem 0.6rem' }}>
                    ★ {selectedProduct.rating.toFixed(1)}
                  </span>
                  <span className="rating-count">({selectedProduct.reviewCount} reviews) &bull; Popularity Score: {selectedProduct.popularity}/100</span>
                </div>

                <div style={{ fontSize: '1.8rem', fontWeight: '800', color: 'var(--navy-dark)', margin: '1rem 0' }}>
                  ${selectedProduct.price.toFixed(2)}
                </div>

                <p style={{ color: 'var(--navy-muted)', lineHeight: '1.6', marginBottom: '1.5rem', fontSize: '0.92rem' }}>
                  {selectedProduct.description}
                </p>

                <div style={{ display: 'flex', gap: '1rem' }}>
                  <button
                    className="search-btn"
                    style={{ flex: 1, justifyContent: 'center', padding: '0.85rem', fontSize: '1rem', borderRadius: 'var(--radius-md)' }}
                    onClick={(e) => handleAddToCart(selectedProduct.id, e)}
                  >
                    🛒 Add to Shopping Cart
                  </button>
                </div>
              </div>
            </div>

            {/* GRAPH BFS RECOMMENDATIONS */}
            <div className="recommendations-section">
              <h3 style={{ fontSize: '1.05rem', fontWeight: '800', color: 'var(--navy-dark)' }}>
                🔗 Similar Products (Product Graph BFS Traversal)
              </h3>
              <p style={{ fontSize: '0.8rem', color: 'var(--navy-muted)' }}>
                Items linked by shared tags &amp; categories in Adjacency Graph
              </p>

              <div className="recs-grid">
                {recommendations.map((rec) => (
                  <div key={rec.id} className="rec-card" onClick={() => handleProductClick(rec)}>
                    <img src={`/images/${rec.image}`} alt={rec.name} className="rec-img" />
                    <h5 style={{ fontSize: '0.82rem', fontWeight: '700', marginTop: '0.4rem', color: 'var(--navy-dark)' }}>{rec.name}</h5>
                    <div style={{ fontSize: '0.88rem', color: 'var(--primary)', fontWeight: '800', marginTop: '0.2rem' }}>
                      ${rec.price.toFixed(2)}
                    </div>
                  </div>
                ))}
              </div>
            </div>
          </div>
        </div>
      )}

      {/* MODAL: CART */}
      {activeModal === 'cart' && (
        <div className="modal-overlay" onClick={() => setActiveModal(null)}>
          <div className="modal-content" onClick={(e) => e.stopPropagation()} style={{ maxWidth: '620px' }}>
            <button className="modal-close" onClick={() => setActiveModal(null)}>✕</button>
            <h2 style={{ fontSize: '1.3rem', fontWeight: '800', marginBottom: '1.25rem', color: 'var(--navy-dark)' }}>
              🛒 Shopping Cart <span style={{ fontSize: '0.8rem', color: 'var(--primary)', fontWeight: '600' }}>(HashMap Backend)</span>
            </h2>

            {cart.items.length === 0 ? (
              <div style={{ textCenter: 'center', padding: '3rem 1rem', color: 'var(--navy-muted)', textAlign: 'center' }}>
                <div style={{ fontSize: '2.5rem', marginBottom: '0.5rem' }}>🛒</div>
                <p style={{ fontWeight: '600' }}>Your cart is empty.</p>
              </div>
            ) : (
              <div>
                {cart.items.map((item, idx) => (
                  <div key={idx} style={{ display: 'flex', alignItems: 'center', justifyContent: 'space-between', padding: '0.85rem 0', borderBottom: '1px solid var(--border-color)' }}>
                    <div style={{ display: 'flex', alignItems: 'center', gap: '1rem' }}>
                      <img src={`/images/${item.product.image}`} style={{ width: '55px', height: '55px', borderRadius: 'var(--radius-sm)', objectFit: 'contain', background: '#F8FAFC' }} />
                      <div>
                        <h4 style={{ fontSize: '0.92rem', color: 'var(--navy-dark)', fontWeight: '700' }}>{item.product.name}</h4>
                        <div style={{ fontSize: '0.85rem', color: 'var(--primary)', fontWeight: '800' }}>${item.product.price.toFixed(2)}</div>
                      </div>
                    </div>

                    <div style={{ display: 'flex', alignItems: 'center', gap: '0.5rem' }}>
                      <button className="nav-btn" style={{ padding: '0.2rem 0.6rem' }} onClick={() => { API.updateCart(item.product.id, item.quantity - 1).then(loadCart); }}>-</button>
                      <span style={{ fontWeight: '800', padding: '0 0.4rem' }}>{item.quantity}</span>
                      <button className="nav-btn" style={{ padding: '0.2rem 0.6rem' }} onClick={() => { API.updateCart(item.product.id, item.quantity + 1).then(loadCart); }}>+</button>
                      <button className="nav-btn" style={{ color: 'var(--error)', borderColor: '#FECDD3' }} onClick={() => { API.removeFromCart(item.product.id).then(loadCart); }}>🗑️</button>
                    </div>
                  </div>
                ))}

                <div style={{ marginTop: '1.5rem', display: 'flex', justifyContent: 'space-between', alignItems: 'center', fontSize: '1.2rem', fontWeight: '800' }}>
                  <span>Total Amount:</span>
                  <span style={{ color: 'var(--success)' }}>${cart.totalAmount.toFixed(2)}</span>
                </div>
              </div>
            )}
          </div>
        </div>
      )}

      {/* MODAL: WISHLIST */}
      {activeModal === 'wishlist' && (
        <div className="modal-overlay" onClick={() => setActiveModal(null)}>
          <div className="modal-content" onClick={(e) => e.stopPropagation()} style={{ maxWidth: '620px' }}>
            <button className="modal-close" onClick={() => setActiveModal(null)}>✕</button>
            <h2 style={{ fontSize: '1.3rem', fontWeight: '800', marginBottom: '1.25rem', color: 'var(--navy-dark)' }}>
              ♡ Saved Wishlist
            </h2>

            {wishlist.products.length === 0 ? (
              <div style={{ textAlign: 'center', padding: '3rem 1rem', color: 'var(--navy-muted)' }}>
                <div style={{ fontSize: '2.5rem', marginBottom: '0.5rem' }}>♡</div>
                <p style={{ fontWeight: '600' }}>No saved items in wishlist.</p>
              </div>
            ) : (
              <div className="products-grid" style={{ gridTemplateColumns: 'repeat(auto-fill, minmax(200px, 1fr))' }}>
                {wishlist.products.map((p) => (
                  <div key={p.id} className="product-card" onClick={() => handleProductClick(p)} style={{ padding: '0.85rem' }}>
                    <div className="product-info">
                      <h4 style={{ fontSize: '0.9rem', color: 'var(--navy-dark)', fontWeight: '700' }}>{p.name}</h4>
                      <div className="product-price" style={{ fontSize: '1.1rem', marginTop: '0.4rem' }}>${p.price.toFixed(2)}</div>
                    </div>
                  </div>
                ))}
              </div>
            )}
          </div>
        </div>
      )}

      {/* MODAL: SEARCH HISTORY */}
      {activeModal === 'history' && (
        <div className="modal-overlay" onClick={() => setActiveModal(null)}>
          <div className="modal-content" onClick={(e) => e.stopPropagation()} style={{ maxWidth: '520px' }}>
            <button className="modal-close" onClick={() => setActiveModal(null)}>✕</button>
            <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'center', marginBottom: '1.25rem' }}>
              <h2 style={{ fontSize: '1.3rem', fontWeight: '800', color: 'var(--navy-dark)' }}>🕒 Search History</h2>
              {history.length > 0 && (
                <button className="nav-btn" style={{ color: 'var(--error)', fontSize: '0.8rem', borderColor: '#FECDD3' }} onClick={() => { API.clearHistory().then(loadHistory); }}>
                  Clear History
                </button>
              )}
            </div>

            {history.length === 0 ? (
              <p style={{ color: 'var(--navy-muted)', padding: '2rem 0', textAlign: 'center' }}>No recent search history.</p>
            ) : (
              <div style={{ display: 'flex', flexDirection: 'column', gap: '0.6rem' }}>
                {history.map((term, idx) => (
                  <div
                    key={idx}
                    className="autocomplete-item white-panel"
                    style={{ borderRadius: 'var(--radius-md)', padding: '0.85rem 1rem' }}
                    onClick={() => { setQuery(term); setActiveModal(null); doSearch(term); }}
                  >
                    <span>🔍 <strong>{term}</strong></span>
                    <span style={{ fontSize: '0.75rem', color: 'var(--primary)', fontWeight: '700' }}>Click to search</span>
                  </div>
                ))}
              </div>
            )}
          </div>
        </div>
      )}
    </div>
  );
}

// Render React App to DOM
const root = ReactDOM.createRoot(document.getElementById('root'));
root.render(<App />);
