/* Editor local: rascunho RGB, confirmado junto com a escolha do tema. */
static int acCustomAberto, acCustomCampo, acCustomHex, acCustomErro;
static int acCustomRgb[3], acCustomTemaOriginal, acCustomCorOriginal, acCustomEdPerfil;
static int acCustomOp, acCustomRgbOp;
static NvPerfilSessao acCustomSessao;

static unsigned acCustomValor(void) {
  return ((unsigned)acCustomRgb[0] << 16) | ((unsigned)acCustomRgb[1] << 8) | (unsigned)acCustomRgb[2];
}

static void acCustomAbrir(void) {
  acCustomOp = uxOp == AJ_PLR_ACENTO ? AJ_PLR_ACENTO : AJ_TEMA;
  acCustomRgbOp = acCustomOp == AJ_PLR_ACENTO ? AJ_PLR_ACENTO_RGB : AJ_ACENTO_CUSTOM_RGB;
  unsigned rgb = (unsigned)valor[acCustomRgbOp];
  acCustomRgb[0] = (rgb >> 16) & 255;
  acCustomRgb[1] = (rgb >> 8) & 255;
  acCustomRgb[2] = rgb & 255;
  acCustomTemaOriginal = valor[acCustomOp];
  acCustomCorOriginal = valor[acCustomRgbOp];
  acCustomEdPerfil = edPerfil;
  acCustomSessao = nv_perfil_sessao_ler();
  acCustomCampo = acCustomHex = acCustomErro = 0;
  acCustomAberto = 1;
}

static int acCustomParse(const char *s, unsigned *rgb) {
  unsigned n = 0;
  if (!s || !rgb) return 0;
  if (*s == '#') s++;
  for (int i = 0; i < 6; i++) {
    unsigned char c = (unsigned char)s[i];
    int v = c >= '0' && c <= '9' ? c - '0' :
            c >= 'a' && c <= 'f' ? c - 'a' + 10 :
            c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
    if (v < 0) return 0;
    n = (n << 4) | (unsigned)v;
  }
  if (s[6]) return 0;
  *rgb = n;
  return 1;
}

static void acCustomAbrirHex(void) {
  char inicial[7];
  snprintf(inicial, sizeof inicial, "%06X", acCustomValor());
  acCustomHex = 1;
  teclado_abrir_com("Personalizada", "HEX: RRGGBB", 6, "0123456789ABCDEF", inicial);
}

static void acCustomSalvar(void) {
  int tema = valor[acCustomOp], rgb = valor[acCustomRgbOp];
  int hTema = herdado[acCustomOp], hRgb = herdado[acCustomRgbOp];
  if (!nv_perfil_sessao_atual(acCustomSessao) || edPerfil != acCustomEdPerfil || pfBloqueado() ||
      tema != acCustomTemaOriginal || rgb != acCustomCorOriginal) {
    uxCancelar();
    uxNotificar("O valor mudou em outra tela. Confira antes de confirmar.");
    return;
  }
  if (!edPerfil && perfis_ativo() == herdPerfil) {
    herdado[acCustomOp] = 0;
    herdado[acCustomRgbOp] = 0;
  }
  valor[acCustomOp] = acCustomOp == AJ_PLR_ACENTO ? PLR_ACENTO_CUSTOM : AJ_TEMA_CUSTOM;
  valor[acCustomRgbOp] = (int)acCustomValor();
  ajOrigem = ajOrigemDireto;
  int ok = gravar();
  ajOrigem = 0;
  if (!ok) {
    valor[acCustomOp] = tema;
    valor[acCustomRgbOp] = rgb;
    herdado[acCustomOp] = hTema;
    herdado[acCustomRgbOp] = hRgb;
    uxNotificar("Não foi possível salvar. O valor anterior foi mantido.");
    return;
  }
  riscoNotar(acCustomOp, tema);
  uxCancelar();
  uxNotificar("Ajuste salvo nesta TV.");
}

static void acCustomEvento(SDL_Keycode k) {
  if (k == SDLK_ESCAPE || k == SDLK_AC_BACK || k == SDLK_BACKSPACE || k == SDLK_DELETE) {
    acCustomAberto = 0;
    return;
  }
  if (k == SDLK_UP && acCustomCampo > 0) acCustomCampo--;
  else if (k == SDLK_DOWN && acCustomCampo < 5) acCustomCampo++;
  else if ((k == SDLK_LEFT || k == SDLK_RIGHT) && acCustomCampo < 3) {
    int v = acCustomRgb[acCustomCampo] + (k == SDLK_RIGHT ? 1 : -1);
    acCustomRgb[acCustomCampo] = v < 0 ? 0 : v > 255 ? 255 : v;
    acCustomErro = 0;
  } else if (k == SDLK_RETURN || k == SDLK_KP_ENTER) {
    if (acCustomCampo == 3) acCustomAbrirHex();
    else if (acCustomCampo == 4) acCustomSalvar();
    else if (acCustomCampo == 5) acCustomAberto = 0;
  }
}
