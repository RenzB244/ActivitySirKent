// server.js (Part 2 - Middleware)

// Middleware: Verify Token
function authenticate(req, res, next) {
  const tokenHeader = req.headers["authorization"];
  if (!tokenHeader) return res.status(403).json({ message: "No token provided" });

  const parts = tokenHeader.split(" ");
  if (parts.length !== 2) return res.status(403).json({ message: "Token format must be 'Bearer <token>'" });

  const token = parts[1];
  jwt.verify(token, SECRET_KEY, (err, decoded) => {
    if (err) return res.status(401).json({ message: "Unauthorized" });
    req.user = decoded;
    next();
  });
}

// Middleware: Admin only
function authorizeAdmin(req, res, next) {
  if (req.user.role !== "admin") return res.status(403).json({ message: "Forbidden: Admins only" });
  next();
}