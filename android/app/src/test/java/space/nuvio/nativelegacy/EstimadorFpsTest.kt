package space.nuvio.nativelegacy

import org.junit.Assert.assertEquals
import org.junit.Test

class EstimadorFpsTest {
    private fun medir(pts: Iterable<Long>): Float? {
        val e = EstimadorFps()
        return pts.firstNotNullOfOrNull { e.quadro(it) }
    }

    // Matroska default time scale: timestamps rounded to the millisecond.
    private fun mkv(fps: Double, quadros: Int = 60) =
        (0 until quadros).map { Math.round(it * 1000.0 / fps) * 1000L }

    @Test fun millisecondTimestampsKeepFilmRatesApart() {
        assertEquals(23.976f, medir(mkv(24000.0 / 1001))!!, 0f)
        assertEquals(24f, medir(mkv(24.0))!!, 0f)
        assertEquals(25f, medir(mkv(25.0))!!, 0f)
    }

    @Test fun droppedFramesAndSeeksDoNotSkewTheRate() {
        val pts = mkv(25.0, 80).filterIndexed { i, _ -> i % 10 != 5 }
        assertEquals(25f, medir(pts.take(20) + pts.drop(20).map { it + 60_000_000L })!!, 0f)
    }
}
