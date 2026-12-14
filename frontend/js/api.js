const API_BASE = 'http://localhost:8080/api';

const API = {
  async fetchAutocomplete(prefix) {
    if (!prefix) return { suggestions: [] };
    const res = await fetch(`${API_BASE}/autocomplete?q=${encodeURIComponent(prefix)}`);
    return await res.json();
  },

  async searchProducts(params = {}) {
    const queryParams = new URLSearchParams();
    if (params.query) queryParams.append('q', params.query);
    if (params.category && params.category !== 'All') queryParams.append('category', params.category);
    if (params.minPrice !== undefined && params.minPrice !== null && params.minPrice !== '') queryParams.append('min_price', params.minPrice);
    if (params.maxPrice !== undefined && params.maxPrice !== null && params.maxPrice !== '') queryParams.append('max_price', params.maxPrice);
    if (params.minRating !== undefined && params.minRating !== null && params.minRating !== '') queryParams.append('min_rating', params.minRating);
    if (params.sortBy) queryParams.append('sort', params.sortBy);
    if (params.page) queryParams.append('page', params.page);

    const res = await fetch(`${API_BASE}/search?${queryParams.toString()}`);
    return await res.json();
  },

  async fetchTopK(k = 6) {
    const res = await fetch(`${API_BASE}/top-k?k=${k}`);
    return await res.json();
  },

  async fetchTrending() {
    const res = await fetch(`${API_BASE}/trending`);
    return await res.json();
  },

  async fetchRecommendations(productId) {
    const res = await fetch(`${API_BASE}/recommendations?id=${productId}`);
    return await res.json();
  },

  async fetchCart() {
    const res = await fetch(`${API_BASE}/cart`);
    return await res.json();
  },

  async addToCart(productId, quantity = 1) {
    const res = await fetch(`${API_BASE}/cart/add`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ productId, quantity })
    });
    return await res.json();
  },

  async updateCart(productId, quantity) {
    const res = await fetch(`${API_BASE}/cart/update`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ productId, quantity })
    });
    return await res.json();
  },

  async removeFromCart(productId) {
    const res = await fetch(`${API_BASE}/cart/remove`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ productId })
    });
    return await res.json();
  },

  async fetchWishlist() {
    const res = await fetch(`${API_BASE}/wishlist`);
    return await res.json();
  },

  async toggleWishlist(productId) {
    const res = await fetch(`${API_BASE}/wishlist/toggle`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ productId })
    });
    return await res.json();
  },

  async fetchHistory() {
    const res = await fetch(`${API_BASE}/history`);
    return await res.json();
  },

  async addHistory(query) {
    if (!query) return;
    const res = await fetch(`${API_BASE}/history/add`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ query })
    });
    return await res.json();
  },

  async clearHistory() {
    const res = await fetch(`${API_BASE}/history`, { method: 'DELETE' });
    return await res.json();
  },

  async fetchCategories() {
    const res = await fetch(`${API_BASE}/categories`);
    return await res.json();
  }
};
