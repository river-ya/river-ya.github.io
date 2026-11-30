// Dynamic Neural Constellation Particle Engine, Card Spotlight, IDE Code Chrome & Mini-Labs.
(() => {
  'use strict';

  const root = document.documentElement;
  const reducedMotion = matchMedia('(prefers-reduced-motion: reduce)');
  const safeGet = key => { try { return localStorage.getItem(key); } catch { return null; } };
  const safeSet = (key, val) => { try { localStorage.setItem(key, val); } catch {} };

  if (safeGet('particles') === 'off') {
    root.dataset.particles = 'off';
  }

  function ready(fn) {
    if (document.readyState === 'loading') {
      document.addEventListener('DOMContentLoaded', fn, { once: true });
    } else {
      fn();
    }
  }

  ready(() => {
    const isTerminalPage = document.body?.dataset.page === '/terminal/';

    // 1. Particle Toggle Controls
    const toggles = [...document.querySelectorAll('[data-particles-toggle]')];
    const isParticlesEnabled = () => root.dataset.particles !== 'off';
    const syncToggles = () => {
      const on = isParticlesEnabled();
      toggles.forEach(btn => btn.setAttribute('aria-pressed', String(on)));
    };
    syncToggles();

    // 2. Ambient Neural & Programmer Constellation Canvas
    let startParticles = () => {};
    let stopParticles = () => {};

    if (!isTerminalPage && document.body) {
      const canvas = document.createElement('canvas');
      canvas.className = 'cyber-canvas';
      canvas.setAttribute('aria-hidden', 'true');
      document.body.prepend(canvas);
      const ctx = canvas.getContext('2d');

      const TOKENS = [
        'λ', '∇L', 'O(log n)', '0x2A', '|>', '∑', '{}',
        '::', '⊗', 'dp[i]', 'git', 'attn', 'x_t→x_0', '→'
      ];

      const PALETTES = {
        dark: {
          nodes: ['#5eead4', '#ffab81', '#a78bfa', '#60a5fa'],
          edge: [94, 234, 212],
          pointerEdge: [167, 139, 250],
          pulse: '#a7f3d0',
          token: 'rgba(148, 163, 184, 0.19)',
          ripple: 'rgba(94, 234, 212, '
        },
        light: {
          nodes: ['#0d9488', '#c2410c', '#6d28d9', '#1d4ed8'],
          edge: [13, 148, 136],
          pointerEdge: [109, 40, 217],
          pulse: '#0f766e',
          token: 'rgba(71, 85, 105, 0.14)',
          ripple: 'rgba(13, 148, 136, '
        }
      };

      let width = 0, height = 0, dpr = 1;
      let nodes = [], glyphs = [], pulses = [], ripples = [], sparks = [];
      let pointer = { x: -9999, y: -9999, active: false };
      let rafId = 0, running = false;

      const getPalette = () => PALETTES[root.dataset.theme === 'light' ? 'light' : 'dark'];

      function seedScene() {
        dpr = Math.min(window.devicePixelRatio || 1, 2);
        width = window.innerWidth;
        height = window.innerHeight;
        canvas.width = Math.max(1, Math.floor(width * dpr));
        canvas.height = Math.max(1, Math.floor(height * dpr));
        ctx.setTransform(dpr, 0, 0, dpr, 0, 0);

        const count = width < 640 ? 22 : width < 1100 ? 36 : 52;
        const glyphCount = width < 640 ? 6 : 13;

        nodes = Array.from({ length: count }, (_, i) => ({
          x: Math.random() * width,
          y: Math.random() * height,
          vx: (Math.random() - 0.5) * 0.38,
          vy: (Math.random() - 0.5) * 0.38,
          r: 1.35 + (i % 4) * 0.45,
          colorIdx: i % 4,
          phase: Math.random() * Math.PI * 2
        }));

        glyphs = Array.from({ length: glyphCount }, (_, i) => ({
          text: TOKENS[i % TOKENS.length],
          x: Math.random() * width,
          y: Math.random() * height,
          vy: -0.12 - Math.random() * 0.18,
          vx: (Math.random() - 0.5) * 0.12,
          size: 10 + (i % 3)
        }));
        pulses = [];
      }

      function renderFrame(animateStep) {
        if (!ctx) return;
        ctx.clearRect(0, 0, width, height);
        if (!isParticlesEnabled()) return;

        const pal = getPalette();
        const linkDist = width < 640 ? 105 : 142;
        const linkDistSq = linkDist * linkDist;

        // Floating programmer micro-tokens
        ctx.font = '11px ui-monospace, SFMono-Regular, Consolas, monospace';
        ctx.fillStyle = pal.token;
        for (const g of glyphs) {
          if (animateStep) {
            g.x += g.vx;
            g.y += g.vy;
            if (g.y < -20) { g.y = height + 16; g.x = Math.random() * width; }
            if (g.x < -40) g.x = width + 30;
            if (g.x > width + 40) g.x = -30;
          }
          ctx.fillText(g.text, g.x, g.y);
        }

        // Move constellation nodes
        if (animateStep) {
          for (const n of nodes) {
            n.phase += 0.018;
            n.x += n.vx;
            n.y += n.vy;
            if (n.x < -12) n.x = width + 12;
            else if (n.x > width + 12) n.x = -12;
            if (n.y < -12) n.y = height + 12;
            else if (n.y > height + 12) n.y = -12;

            if (pointer.active) {
              const dx = n.x - pointer.x;
              const dy = n.y - pointer.y;
              const d2 = dx * dx + dy * dy;
              if (d2 > 1 && d2 < 165 * 165) {
                const dist = Math.sqrt(d2);
                const force = (165 - dist) / 165 * 0.022;
                n.x += (dx / dist) * force * 8 - (dy / dist) * force * 3;
                n.y += (dy / dist) * force * 8 + (dx / dist) * force * 3;
              }
            }
          }
        }

        // Synaptic edges & occasional traveling packets
        ctx.lineWidth = 0.85;
        for (let i = 0; i < nodes.length; i++) {
          const a = nodes[i];
          for (let j = i + 1; j < nodes.length; j++) {
            const b = nodes[j];
            const dx = a.x - b.x;
            const dy = a.y - b.y;
            const d2 = dx * dx + dy * dy;
            if (d2 < linkDistSq) {
              const alpha = (1 - Math.sqrt(d2) / linkDist) * 0.21;
              ctx.strokeStyle = `rgba(${pal.edge[0]},${pal.edge[1]},${pal.edge[2]},${alpha.toFixed(3)})`;
              ctx.beginPath();
              ctx.moveTo(a.x, a.y);
              ctx.lineTo(b.x, b.y);
              ctx.stroke();

              if (animateStep && pulses.length < 5 && Math.random() < 0.00055) {
                pulses.push({ a, b, t: 0, speed: 0.014 + Math.random() * 0.012 });
              }
            }
          }

          // Pointer synaptic connections
          if (pointer.active) {
            const pdx = a.x - pointer.x;
            const pdy = a.y - pointer.y;
            const pd2 = pdx * pdx + pdy * pdy;
            if (pd2 < 175 * 175) {
              const pAlpha = (1 - Math.sqrt(pd2) / 175) * 0.34;
              ctx.strokeStyle = `rgba(${pal.pointerEdge[0]},${pal.pointerEdge[1]},${pal.pointerEdge[2]},${pAlpha.toFixed(3)})`;
              ctx.beginPath();
              ctx.moveTo(pointer.x, pointer.y);
              ctx.lineTo(a.x, a.y);
              ctx.stroke();
            }
          }
        }

        // Traveling signal packets
        for (let i = pulses.length - 1; i >= 0; i--) {
          const p = pulses[i];
          if (animateStep) p.t += p.speed;
          if (p.t >= 1) {
            pulses.splice(i, 1);
            continue;
          }
          const px = p.a.x + (p.b.x - p.a.x) * p.t;
          const py = p.a.y + (p.b.y - p.a.y) * p.t;
          ctx.fillStyle = pal.pulse;
          ctx.beginPath();
          ctx.arc(px, py, 2.1, 0, Math.PI * 2);
          ctx.fill();
        }

        // Draw constellation nodes
        for (const n of nodes) {
          const pulseR = n.r + Math.sin(n.phase) * 0.35;
          ctx.fillStyle = pal.nodes[n.colorIdx];
          ctx.globalAlpha = 0.65;
          ctx.beginPath();
          ctx.arc(n.x, n.y, Math.max(0.8, pulseR), 0, Math.PI * 2);
          ctx.fill();
        }
        ctx.globalAlpha = 1;

        // Click BFS ripples & binary sparks
        for (let i = ripples.length - 1; i >= 0; i--) {
          const r = ripples[i];
          if (animateStep) {
            r.radius += 3.6;
            r.alpha *= 0.955;
          }
          if (r.alpha < 0.015) {
            ripples.splice(i, 1);
            continue;
          }
          ctx.strokeStyle = pal.ripple + r.alpha.toFixed(3) + ')';
          ctx.lineWidth = 1.25;
          ctx.beginPath();
          ctx.arc(r.x, r.y, r.radius, 0, Math.PI * 2);
          ctx.stroke();
        }

        ctx.font = '10px ui-monospace, SFMono-Regular, Consolas, monospace';
        for (let i = sparks.length - 1; i >= 0; i--) {
          const s = sparks[i];
          if (animateStep) {
            s.x += s.vx;
            s.y += s.vy;
            s.vy += 0.03;
            s.life -= 0.026;
          }
          if (s.life <= 0) {
            sparks.splice(i, 1);
            continue;
          }
          ctx.globalAlpha = Math.max(0, s.life);
          ctx.fillStyle = pal.nodes[s.colorIdx];
          ctx.fillText(s.char, s.x, s.y);
        }
        ctx.globalAlpha = 1;
      }

      function tick() {
        if (!running) return;
        if (!document.hidden && !root.classList.contains('intro-open')) {
          renderFrame(true);
        }
        rafId = requestAnimationFrame(tick);
      }

      startParticles = () => {
        if (!isParticlesEnabled()) {
          stopParticles();
          ctx?.clearRect(0, 0, width, height);
          return;
        }
        if (reducedMotion.matches) {
          stopParticles();
          renderFrame(false);
          return;
        }
        if (running) return;
        running = true;
        rafId = requestAnimationFrame(tick);
      };

      stopParticles = () => {
        running = false;
        if (rafId) cancelAnimationFrame(rafId);
        rafId = 0;
      };

      seedScene();
      startParticles();

      let resizeTimer = 0;
      window.addEventListener('resize', () => {
        clearTimeout(resizeTimer);
        resizeTimer = setTimeout(() => {
          seedScene();
          if (reducedMotion.matches && isParticlesEnabled()) renderFrame(false);
        }, 120);
      });

      window.addEventListener('pointermove', e => {
        pointer.x = e.clientX;
        pointer.y = e.clientY;
        pointer.active = true;
      }, { passive: true });
      window.addEventListener('pointerleave', () => { pointer.active = false; });

      window.addEventListener('click', e => {
        if (!isParticlesEnabled() || reducedMotion.matches) return;
        if (e.target.closest('a,button,input,select,summary,dialog,.dev-workbench')) return;
        ripples.push({ x: e.clientX, y: e.clientY, radius: 6, alpha: 0.48 });
        const chars = ['0', '1', 'λ', '*', '+', '{}'];
        for (let k = 0; k < 7; k++) {
          const angle = (Math.PI * 2 * k) / 7 + Math.random() * 0.4;
          const speed = 1.1 + Math.random() * 1.6;
          sparks.push({
            x: e.clientX,
            y: e.clientY,
            vx: Math.cos(angle) * speed,
            vy: Math.sin(angle) * speed - 0.5,
            char: chars[k % chars.length],
            colorIdx: k % 4,
            life: 0.95
          });
        }
      });

      reducedMotion.addEventListener('change', startParticles);
      new MutationObserver(() => {
        if (reducedMotion.matches && isParticlesEnabled()) renderFrame(false);
      }).observe(root, { attributes: true, attributeFilter: ['data-theme'] });
    }

    toggles.forEach(btn => {
      btn.addEventListener('click', () => {
        const next = isParticlesEnabled() ? 'off' : 'on';
        if (next === 'off') root.dataset.particles = 'off';
        else delete root.dataset.particles;
        safeSet('particles', next);
        syncToggles();
        startParticles();
      });
    });

    // 3. Interactive Card Mouse Spotlight
    const spotSelector = '.post-card, .update-list li, .dev-workbench, .timeline-card';
    document.addEventListener('pointermove', e => {
      const card = e.target.closest?.(spotSelector);
      if (!card) return;
      const rect = card.getBoundingClientRect();
      card.style.setProperty('--spot-x', (e.clientX - rect.left).toFixed(1) + 'px');
      card.style.setProperty('--spot-y', (e.clientY - rect.top).toFixed(1) + 'px');
    }, { passive: true });

    // 4. Reading Progress Bar & IDE Code Block Header + Copy Button
    if (document.body?.classList.contains('single') || document.querySelector('.article-layout')) {
      const bar = document.createElement('div');
      bar.className = 'reading-progress';
      bar.setAttribute('aria-hidden', 'true');
      document.body.append(bar);
      const updateProgress = () => {
        const scrollable = document.documentElement.scrollHeight - window.innerHeight;
        const ratio = scrollable > 20 ? Math.min(1, Math.max(0, window.scrollY / scrollable)) : 0;
        bar.style.setProperty('--read-progress', ratio.toFixed(4));
      };
      window.addEventListener('scroll', updateProgress, { passive: true });
      window.addEventListener('resize', updateProgress, { passive: true });
      updateProgress();
    }

    const isZh = root.lang === 'zh-CN';
    document.querySelectorAll('.prose pre.highlight').forEach(pre => {
      if (pre.parentElement?.classList.contains('code-frame')) return;
      const frame = document.createElement('div');
      frame.className = 'code-frame';
      const header = document.createElement('div');
      header.className = 'code-frame-bar';

      const left = document.createElement('span');
      left.className = 'code-frame-left';
      left.setAttribute('aria-hidden', 'true');
      const dots = document.createElement('span');
      dots.className = 'wb-dots';
      dots.innerHTML = '<i></i><i></i><i></i>';
      const lang = document.createElement('span');
      lang.className = 'code-frame-lang';
      lang.textContent = pre.dataset.lang || 'code';
      left.append(dots, lang);

      const copyBtn = document.createElement('button');
      copyBtn.type = 'button';
      copyBtn.className = 'code-copy-btn';
      const copyLabel = isZh ? '复制' : 'Copy';
      const copiedLabel = isZh ? '已复制 ✓' : 'Copied ✓';
      copyBtn.textContent = copyLabel;
      copyBtn.addEventListener('click', async () => {
        const text = pre.querySelector('code')?.innerText ?? pre.innerText;
        try {
          await navigator.clipboard.writeText(text);
        } catch {
          const area = document.createElement('textarea');
          area.value = text;
          area.style.position = 'fixed';
          area.style.opacity = '0';
          document.body.append(area);
          area.select();
          try { document.execCommand('copy'); } catch {}
          area.remove();
        }
        copyBtn.textContent = copiedLabel;
        copyBtn.classList.add('is-copied');
        setTimeout(() => {
          copyBtn.textContent = copyLabel;
          copyBtn.classList.remove('is-copied');
        }, 1800);
      });

      header.append(left, copyBtn);
      pre.replaceWith(frame);
      frame.append(header, pre);
    });

    // 5. Live Clock & Developer Workbench Mini-Labs on Workspace Home
    const clockEl = document.querySelector('[data-dev-clock]');
    if (clockEl) {
      const renderClock = () => {
        const now = new Date();
        clockEl.textContent = now.toTimeString().slice(0, 8) + ' LOCAL';
      };
      renderClock();
      setInterval(renderClock, 1000);
    }

    const workbench = document.querySelector('[data-workbench]');
    if (workbench) {
      const tabs = [...workbench.querySelectorAll('[data-lab-tab]')];
      const panels = [...workbench.querySelectorAll('[data-lab-panel]')];
      let activeTab = 'neofetch';
      let ensureDiffusion = () => {};

      tabs.forEach(tab => {
        tab.addEventListener('click', () => {
          activeTab = tab.dataset.labTab;
          tabs.forEach(t => t.setAttribute('aria-selected', String(t === tab)));
          panels.forEach(p => { p.hidden = p.dataset.labPanel !== activeTab; });
          if (activeTab === 'diffusion') ensureDiffusion();
        });
      });

      // Mini-Lab A: Interactive 2D Diffusion Denoising Sampler (x_T -> x_0)
      const diffCanvas = workbench.querySelector('[data-diffusion-canvas]');
      if (diffCanvas) {
        const dctx = diffCanvas.getContext('2d');
        const stepOut = workbench.querySelector('[data-diff-step]');
        const snrOut = workbench.querySelector('[data-diff-snr]');
        const shapeBtns = [...workbench.querySelectorAll('[data-diff-shape]')];
        const resampleBtn = workbench.querySelector('[data-diff-resample]');
        const N = 150;
        let shape = 'infinity';
        let step = 1000;
        let pts = [];
        let diffRaf = 0;

        function targetPoint(i, total, mode, w, h) {
          const u = (i / total) * Math.PI * 2;
          const cx = w / 2, cy = h / 2;
          const scale = Math.min(w * 0.34, h * 0.38);
          if (mode === 'code') {
            // </> programmer glyph manifold
            const seg = i % 3;
            const f = ((i / 3) | 0) / Math.ceil(total / 3);
            if (seg === 0) {
              const y = (f - 0.5) * 1.4;
              const x = -1.15 + Math.abs(y) * 0.65;
              return [cx + x * scale, cy + y * scale];
            } else if (seg === 1) {
              const y = (f - 0.5) * 1.65;
              const x = -y * 0.36;
              return [cx + x * scale, cy + y * scale];
            } else {
              const y = (f - 0.5) * 1.4;
              const x = 1.15 - Math.abs(y) * 0.65;
              return [cx + x * scale, cy + y * scale];
            }
          }
          if (mode === 'ring') {
            const r = scale * (0.85 + 0.18 * Math.cos(3 * u));
            return [cx + Math.cos(u) * r, cy + Math.sin(u) * r * 0.82];
          }
          // Lemniscate of Bernoulli (∞ manifold)
          const denom = 1 + Math.sin(u) * Math.sin(u);
          const x = (Math.cos(u) / denom) * scale * 1.45;
          const y = ((Math.sin(u) * Math.cos(u)) / denom) * scale * 1.35;
          return [cx + x, cy + y];
        }

        function resetDiffusion(converged = false) {
          const rect = diffCanvas.getBoundingClientRect();
          const w = Math.max(220, rect.width || 320);
          const h = Math.max(120, rect.height || 156);
          const ratio = Math.min(window.devicePixelRatio || 1, 2);
          diffCanvas.width = Math.floor(w * ratio);
          diffCanvas.height = Math.floor(h * ratio);
          dctx.setTransform(ratio, 0, 0, ratio, 0, 0);

          step = converged ? 0 : 1000;
          pts = Array.from({ length: N }, (_, i) => {
            const [tx, ty] = targetPoint(i, N, shape, w, h);
            return {
              x: converged ? tx : w * 0.5 + (Math.random() - 0.5) * w * 0.88,
              y: converged ? ty : h * 0.5 + (Math.random() - 0.5) * h * 0.84,
              tx, ty,
              hue: i % 3
            };
          });
          drawDiffusion(w, h);
        }

        function drawDiffusion(w, h) {
          dctx.clearRect(0, 0, w, h);
          const light = root.dataset.theme === 'light';
          const colors = light
            ? ['#0d9488', '#6d28d9', '#c2410c']
            : ['#5eead4', '#a78bfa', '#ffab81'];

          for (let i = 0; i < pts.length; i++) {
            const p = pts[i];
            dctx.fillStyle = colors[p.hue];
            dctx.globalAlpha = 0.82;
            dctx.beginPath();
            dctx.arc(p.x, p.y, 2.1, 0, Math.PI * 2);
            dctx.fill();
          }
          dctx.globalAlpha = 1;
          if (stepOut) stepOut.textContent = String(step);
          if (snrOut) {
            const snr = ((1 - step / 1000) * 24 - 6).toFixed(1);
            snrOut.textContent = (snr >= 0 ? '+' : '') + snr + ' dB';
          }
        }

        function stepDiffusion() {
          cancelAnimationFrame(diffRaf);
          const rect = diffCanvas.getBoundingClientRect();
          const w = Math.max(220, rect.width || 320);
          const h = Math.max(120, rect.height || 156);
          if (step > 0) {
            step = Math.max(0, step - 16);
            const progress = 1 - step / 1000;
            const noiseScale = (1 - progress) * 2.6;
            for (const p of pts) {
              p.x += (p.tx - p.x) * (0.065 + progress * 0.08) + (Math.random() - 0.5) * noiseScale;
              p.y += (p.ty - p.y) * (0.065 + progress * 0.08) + (Math.random() - 0.5) * noiseScale;
            }
            drawDiffusion(w, h);
            if (!reducedMotion.matches && activeTab === 'diffusion') {
              diffRaf = requestAnimationFrame(stepDiffusion);
            }
          } else {
            drawDiffusion(w, h);
          }
        }

        ensureDiffusion = () => {
          resetDiffusion(reducedMotion.matches);
          if (!reducedMotion.matches) stepDiffusion();
        };

        shapeBtns.forEach(btn => {
          btn.addEventListener('click', () => {
            shape = btn.dataset.diffShape;
            shapeBtns.forEach(b => b.setAttribute('aria-pressed', String(b === btn)));
            ensureDiffusion();
          });
        });
        resampleBtn?.addEventListener('click', () => ensureDiffusion());
      }

      // Mini-Lab B: Interactive Binary Search Stepper
      const bsGrid = workbench.querySelector('[data-bs-grid]');
      if (bsGrid) {
        const ARR = [3, 8, 14, 19, 23, 31, 42, 56];
        const TARGETS = [23, 8, 42, 14, 56];
        let targetIdx = 0;
        let L = 0, R = ARR.length - 1, mid = -1, done = false;
        const traceOut = workbench.querySelector('[data-bs-trace]');
        const stepBtn = workbench.querySelector('[data-bs-step]');
        const resetBtn = workbench.querySelector('[data-bs-reset]');

        const cells = ARR.map((val, idx) => {
          const div = document.createElement('div');
          div.className = 'bs-cell';
          div.innerHTML = `<span>${val}</span><small>[${idx}]</small>`;
          bsGrid.append(div);
          return div;
        });

        function renderBS() {
          const target = TARGETS[targetIdx];
          cells.forEach((cell, idx) => {
            cell.className = 'bs-cell';
            if (idx < L || idx > R) cell.classList.add('is-out');
            else if (done && idx === mid) cell.classList.add('is-found');
            else if (idx === mid) cell.classList.add('is-mid');
            else if (idx === L || idx === R) cell.classList.add('is-bound');
          });
          if (traceOut) {
            if (done) {
              traceOut.innerHTML = `target=<b>${target}</b> → found at index <b>${mid}</b> (O(log n))`;
            } else if (mid === -1) {
              traceOut.innerHTML = `target=<b>${target}</b> · L=<b>${L}</b>, R=<b>${R}</b> · ready`;
            } else {
              const cmp = ARR[mid] < target ? '&lt;' : '&gt;';
              traceOut.innerHTML = `target=<b>${target}</b> · mid=<b>${mid}</b> (a[${mid}]=${ARR[mid]} ${cmp} ${target}) → [${L}, ${R}]`;
            }
          }
        }

        stepBtn?.addEventListener('click', () => {
          const target = TARGETS[targetIdx];
          if (done || L > R) {
            targetIdx = (targetIdx + 1) % TARGETS.length;
            L = 0; R = ARR.length - 1; mid = -1; done = false;
            renderBS();
            return;
          }
          mid = L + ((R - L) >> 1);
          if (ARR[mid] === target) {
            done = true;
          } else if (ARR[mid] < target) {
            L = mid + 1;
          } else {
            R = mid - 1;
          }
          renderBS();
        });

        resetBtn?.addEventListener('click', () => {
          targetIdx = (targetIdx + 1) % TARGETS.length;
          L = 0; R = ARR.length - 1; mid = -1; done = false;
          renderBS();
        });

        renderBS();
      }
    }
  });
})();
