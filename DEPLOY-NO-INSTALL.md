# No Local Installation Required - Cloud Deployment Guide

Since you can't install Docker or Node.js locally, here are **3 alternative ways** to run the telemetry system:

## ✅ Option 1: GitHub Codespaces (RECOMMENDED - 100% Browser-Based)

**Completely free, nothing to install, runs in your browser.**

### Steps:
1. **Push code to GitHub**:
   ```powershell
   # Initialize git repo (if not already)
   git init
   git add .
   git commit -m "Initial telemetry system"
   
   # Create repo on GitHub and push
   git remote add origin https://github.com/YOUR-USERNAME/vehicle-telemetry.git
   git push -u origin main
   ```

2. **Open in Codespaces**:
   - Go to your GitHub repo
   - Click green "Code" button → "Codespaces" tab
   - Click "Create codespace on main"
   - Wait ~30 seconds for environment to load (comes with Node.js and Docker pre-installed!)

3. **Run in Codespaces terminal**:
   ```bash
   # Terminal 1 - Ingest service
   cd ingest-service && npm install && npm start
   
   # Terminal 2 - API service  
   cd api && npm install && npm start
   
   # Terminal 3 - Dashboard
   cd dashboard && npm install && npm start
   ```

4. **Access services**:
   - Codespaces will auto-forward ports 3000, 3001, 8080
   - Click "Ports" tab in VS Code, then click globe icon next to port 8080
   - Dashboard opens in browser!

5. **Send test data**:
   ```bash
   curl -X POST http://localhost:3000/ingest/telemetry \
     -H "Content-Type: application/json" \
     -d '{"vehicleId":"V001","timestamp":1700000000000,"lat":37.7749,"lon":-122.4194,"speedKph":65.5,"batteryPct":78}'
   ```

**Cost: FREE** (60 hours/month free tier)

---

## ✅ Option 2: Azure Web Apps (Cloud Deployment)

**Deploy directly to Azure without any local tools.**

### Prerequisites:
- Azure account (free tier available)
- Push code to GitHub repo (see Option 1, step 1)

### Steps:

1. **Go to Azure Portal** (portal.azure.com)

2. **Create Web App for Ingest Service**:
   - Click "Create a resource" → "Web App"
   - Name: `telemetry-ingest`
   - Runtime: Node 18 LTS
   - Region: Choose nearest
   - Plan: Free F1
   - Click "Deployment" → Enable GitHub Actions
   - Connect your repo, select `ingest-service` folder
   - Click "Review + Create"

3. **Create Web App for API Service**:
   - Repeat above for `telemetry-api`
   - Select `api` folder

4. **Create Static Web App for Dashboard**:
   - "Create a resource" → "Static Web App"
   - Name: `telemetry-dashboard`
   - Connect GitHub repo
   - Build preset: Custom
   - App location: `/dashboard`
   - Click "Review + Create"

5. **Test**:
   - Services get URLs like: `https://telemetry-ingest.azurewebsites.net`
   - Update dashboard/index.html line 181: change API_BASE to your API URL
   - Push changes, GitHub Actions auto-deploys!

**Cost: FREE** (Free tier for all services)

---

## ✅ Option 3: Online IDEs (Instant Testing)

**Test immediately without any setup.**

### A. Replit (replit.com)
1. Sign up (free)
2. Click "Create Repl" → "Import from GitHub"
3. Paste your repo URL
4. Replit auto-detects Node.js
5. Click "Run" → services start automatically
6. Replit provides public URLs for each port

### B. Gitpod (gitpod.io)
1. Sign up with GitHub
2. Go to: `https://gitpod.io/#https://github.com/YOUR-USERNAME/vehicle-telemetry`
3. Workspace opens with VS Code in browser
4. Run same commands as Codespaces
5. Auto port forwarding

**Cost: FREE** (both have generous free tiers)

---

## ✅ Option 4: Use Existing Cloud Shell

If you have access to **Azure Cloud Shell** or **AWS CloudShell**:

```bash
# Clone your repo
git clone https://github.com/YOUR-USERNAME/vehicle-telemetry.git
cd vehicle-telemetry

# Install and run (Node.js pre-installed in Cloud Shell)
cd ingest-service && npm install && npm start &
cd ../api && npm install && npm start &
cd ../dashboard && npm install && npm start &
```

---

## 📊 Comparison Table

| Option | Setup Time | Cost | Best For |
|--------|-----------|------|----------|
| **GitHub Codespaces** | 1 min | FREE | Quick dev/demo |
| **Azure Web Apps** | 10 min | FREE | Production demo |
| **Replit/Gitpod** | 2 min | FREE | Instant testing |
| **Cloud Shell** | 2 min | FREE | Quick CLI access |

---

## 🎯 My Recommendation: GitHub Codespaces

**Why?**
- ✅ Zero installation
- ✅ Full VS Code in browser
- ✅ Node.js + Docker pre-installed
- ✅ Free 60 hours/month
- ✅ Can share live preview URL with stakeholders
- ✅ Same environment as production CI/CD

**Just push to GitHub and click "Open in Codespaces"!**

---

## 🚀 Quick GitHub Setup

If you don't have the code on GitHub yet:

```powershell
# Initialize repo
cd c:\Users\IOQ1COB\Desktop\STC
git init
git add .
git commit -m "Initial vehicle telemetry system"

# Create repo on GitHub (via web browser):
# 1. Go to github.com/new
# 2. Name: vehicle-telemetry
# 3. Click Create

# Push to GitHub
git remote add origin https://github.com/YOUR-USERNAME/vehicle-telemetry.git
git branch -M main
git push -u origin main

# Now open: https://github.com/YOUR-USERNAME/vehicle-telemetry
# Click: Code → Codespaces → Create codespace
```

---

## 📞 Need Help?

**What to do next:**
1. Choose **Option 1 (Codespaces)** if you want the easiest path
2. Push code to GitHub (instructions above)
3. Open in Codespaces
4. Services run automatically in browser!

Let me know which option you'd like to try and I can provide more detailed steps!
