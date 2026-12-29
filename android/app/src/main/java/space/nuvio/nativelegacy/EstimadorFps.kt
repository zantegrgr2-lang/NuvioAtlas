package space.nuvio.nativelegacy

// MKV and TS usually carry no frame rate in the track format, so the AFR
// measures it from the presentation timestamps of the frames being shown.
internal class EstimadorFps(private val amostras: Int = 48) {
    private val deltas = LongArray(amostras)
    private var n = 0
    private var anterior = Long.MIN_VALUE
    private var pronto = false

    /** Returns the rate once, when enough frames were seen; otherwise null. */
    fun quadro(ptsUs: Long): Float? {
        if (pronto) return null
        val delta = if (anterior == Long.MIN_VALUE) 0L else ptsUs - anterior
        anterior = ptsUs
        // Ignores the first frame, seeks and other discontinuities (below 5 fps).
        if (delta <= 0L || delta > 200_000L) return null
        deltas[n++] = delta
        if (n < amostras) return null
        val mediana = deltas.sortedArray()[n / 2]
        // Average without the dropped frames; a median alone would read the
        // millisecond-rounded MKV timestamps (41/42 ms) as 23.8 fps.
        val bons = deltas.filter { it > mediana / 2 && it < mediana * 3 / 2 }
        val fps = (1_000_000.0 / bons.average()).toFloat()
        val padrao = PADROES.minByOrNull { kotlin.math.abs(it - fps) }!!
        pronto = true
        return if (kotlin.math.abs(padrao - fps) / padrao < 0.006f) padrao else fps
    }

    private companion object {
        val PADROES = floatArrayOf(23.976f, 24f, 25f, 29.97f, 30f, 50f, 59.94f, 60f)
    }
}
