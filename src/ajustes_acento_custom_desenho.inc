static void acCustomPontFoco(int campo, int b) {
  (void)b;
  if (acCustomAberto) acCustomCampo = campo;
}

static void acCustomPontCor(int campo, int valorCor) {
  if (!acCustomAberto || campo < 0 || campo > 2) return;
  acCustomCampo = campo;
  acCustomRgb[campo] = valorCor;
  acCustomErro = 0;
}

static void acCustomPontPasso(int campo, int passo) {
  if (!acCustomAberto || campo < 0 || campo > 2) return;
  acCustomCampo = campo;
  acCustomEvento(passo < 0 ? SDLK_LEFT : SDLK_RIGHT);
}

static void acCustomPontAcao(int campo, int b) {
  (void)b;
  if (!acCustomAberto) return;
  acCustomCampo = campo;
  acCustomEvento(SDLK_RETURN);
}

static void acCustomTexto(const char *s, float x, float y, float alpha) {
  TxtLinha t = ajTxt(TXT_V2_24, i18n(s));
  txt_desenhar_alpha(t, x, y, alpha);
}

static void acCustomDesenhar(void) {
  static const char *nomes[3] = { "Vermelho", "Verde", "Azul" };
  float q = fminf(1.0f, fminf((NV_VTELA_W - 40.0f) / 900.0f, (NV_VTELA_H - 40.0f) / 700.0f));
  float w = 900.0f * q, h = 700.0f * q;
  float x = (NV_VTELA_W - w) * 0.5f, y = (NV_VTELA_H - h) * 0.5f;
  char buf[64];
  if (!acCustomAberto || q <= 0.0f) return;
  ponteiro_camada();
  gfx_cor((GfxRect){0, 0, NV_VTELA_W, NV_VTELA_H}, 0, 0, 0, 0, 0.78f);
  gfx_cor((GfxRect){x, y, w, h}, 24.0f * q / h, 0.09f, 0.10f, 0.12f, 1);
  acCustomTexto("Personalizada", x + 36*q, y + 24*q, 1);
  gfx_cor((GfxRect){x + 36*q, y + 75*q, 140*q, 75*q}, 0.15f,
          acCustomRgb[0] / 255.0f, acCustomRgb[1] / 255.0f, acCustomRgb[2] / 255.0f, 1);
  gfx_anel((GfxRect){x + 36*q, y + 75*q, 140*q, 75*q}, 0.15f, 2*q, 1, 1, 1, 0.8f);
  snprintf(buf, sizeof buf, "#%06X", acCustomValor());
  acCustomTexto(buf, x + 205*q, y + 95*q, 1);
  for (int c = 0; c < 3; c++) {
    float cy = y + (195.0f + 92.0f*c)*q, bx = x + 220*q, bw = 500*q;
    if (acCustomCampo == c)
      gfx_anel((GfxRect){x + 24*q, cy - 6*q, 840*q, 58*q}, 0.2f, 2*q, 1, 1, 1, 0.9f);
    acCustomTexto(nomes[c], x + 36*q, cy, acCustomCampo == c ? 1 : 0.7f);
    for (int j = 0; j < 32; j++) {
      float rgb[3] = { acCustomRgb[0]/255.0f, acCustomRgb[1]/255.0f, acCustomRgb[2]/255.0f };
      rgb[c] = (float)j / 31.0f;
      gfx_cor((GfxRect){ bx + bw*j/32.0f, cy + 10*q, bw/32.0f + 1, 24*q },
              0, rgb[0], rgb[1], rgb[2], 1);
      ponteiro_alvo(bx + bw*j/32.0f, cy, bw/32.0f + 1, 45*q, acCustomPontFoco, acCustomPontCor, c, (j*255+15)/31);
    }
    float px = bx + bw*acCustomRgb[c]/255.0f;
    gfx_cor((GfxRect){px - 3*q, cy + 3*q, 6*q, 38*q}, 0, 1, 1, 1, 1);
    snprintf(buf, sizeof buf, "%d", acCustomRgb[c]);
    acCustomTexto("-", x + 730*q, cy, 1);
    acCustomTexto(buf, x + 760*q, cy, 1);
    acCustomTexto("+", x + 830*q, cy, 1);
    ponteiro_alvo(x + 730*q, cy, 28*q, 45*q, acCustomPontFoco, acCustomPontPasso, c, -1);
    ponteiro_alvo(x + 830*q, cy, 34*q, 45*q, acCustomPontFoco, acCustomPontPasso, c, 1);
  }
  if (acCustomCampo == 3)
    gfx_anel((GfxRect){x + 24*q, y + 490*q, 840*q, 54*q}, 0.2f, 2*q, 1, 1, 1, 0.9f);
  acCustomTexto("HEX", x + 36*q, y + 500*q, acCustomCampo == 3 ? 1 : 0.65f);
  snprintf(buf, sizeof buf, "#%06X", acCustomValor());
  acCustomTexto(buf, x + 220*q, y + 500*q, 1);
  ponteiro_alvo(x + 24*q, y + 490*q, 840*q, 54*q, acCustomPontFoco, acCustomPontAcao, 3, 0);
  if (acCustomErro) acCustomTexto("HEX: RRGGBB", x + 36*q, y + 550*q, 1);
  for (int c = 4; c <= 5; c++) {
    GfxRect r = { x + (c == 4 ? 36 : 300)*q, y + 610*q, 230*q, 55*q };
    gfx_cor(r, 0.25f, 1, 1, 1, acCustomCampo == c ? 0.25f : 0.08f);
    acCustomTexto(c == 4 ? "Salvar" : "Cancelar", r.x + 25*q, r.y + 10*q, 1);
    ponteiro_alvo(r.x, r.y, r.w, r.h, acCustomPontFoco, acCustomPontAcao, c, 0);
  }
}
