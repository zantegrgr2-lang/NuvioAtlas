package space.nuvio.nativelegacy

import android.app.Activity
import android.content.Intent
import android.graphics.Bitmap
import android.graphics.BitmapFactory
import android.net.Uri
import android.system.Os
import java.io.File
import java.io.IOException

/** Imports one local image and stores a bounded JPEG for the Home stage. */
class HomeBackdropImport(private val activity: Activity) {
    private var pending = false
    private var closed = false
    private var event: String? = null
    @Volatile var escolhendoArquivo = false
        private set

    @Synchronized fun abrir(): Boolean {
        if (closed || pending || activity.isFinishing || activity.isDestroyed) return false
        pending = true
        activity.runOnUiThread {
            synchronized(this) {
                if (closed || !pending) return@runOnUiThread
                try {
                    escolhendoArquivo = true
                    @Suppress("DEPRECATION")
                    activity.startActivityForResult(documento(), PEDIDO)
                } catch (_: Exception) {
                    escolhendoArquivo = false
                    event = "F"
                }
            }
        }
        return true
    }

    @Synchronized fun salvar(out: android.os.Bundle) {
        if (pending && escolhendoArquivo) out.putBoolean("homeBackdropImport", true)
    }

    @Synchronized fun restaurar(state: android.os.Bundle?) {
        if (state?.getBoolean("homeBackdropImport", false) == true) {
            pending = true
            event = "C"
        }
    }

    @Synchronized fun proximo(): String? {
        val result = event ?: return null
        event = null
        pending = false
        return result
    }

    @Synchronized fun fechar() {
        closed = true
        escolhendoArquivo = false
        event = null
        pending = false
    }

    @Synchronized fun resultado(code: Int, result: Int, data: Intent?): Boolean {
        if (code != PEDIDO) return false
        if (closed || !pending || !escolhendoArquivo) return true
        escolhendoArquivo = false
        val uri = data?.data
        if (result != Activity.RESULT_OK || uri == null) {
            event = "C"
            return true
        }
        Thread({ importar(uri) }, "nuvio-home-backdrop").start()
        return true
    }

    private fun importar(uri: Uri) {
        val dir = File(activity.filesDir, "dados")
        val entrada = File(dir, "home-backdrop-import.tmp")
        val saida = File(dir, "home-backdrop.jpg.tmp")
        var bitmap: Bitmap? = null
        val resposta = try {
            if (!dir.isDirectory && !dir.mkdirs()) throw IOException("cannot create app data directory")
            if (entrada.exists() && !entrada.delete()) throw IOException("cannot replace stale import")
            if (!entrada.createNewFile()) throw IOException("cannot create import file")
            activity.contentResolver.openInputStream(uri)?.use { input ->
                entrada.outputStream().use { output ->
                    val buffer = ByteArray(16 * 1024)
                    var total = 0
                    while (true) {
                        val n = input.read(buffer)
                        if (n < 0) break
                        if (n == 0) {
                            val one = input.read()
                            if (one < 0) break
                            if (total == MAX_BYTES) throw IOException("image too large")
                            output.write(one)
                            total++
                            continue
                        }
                        if (n > MAX_BYTES - total) throw IOException("image too large")
                        output.write(buffer, 0, n)
                        total += n
                    }
                    if (total == 0) throw IOException("empty image")
                }
            } ?: throw IOException("cannot read selected image")

            val bounds = BitmapFactory.Options().apply { inJustDecodeBounds = true }
            BitmapFactory.decodeFile(entrada.absolutePath, bounds)
            if (bounds.outWidth < 1 || bounds.outHeight < 1 ||
                bounds.outWidth > MAX_DIMENSION || bounds.outHeight > MAX_DIMENSION)
                throw IOException("unsupported image dimensions")

            val options = BitmapFactory.Options()
            while (bounds.outWidth / options.inSampleSize > MAX_WIDTH ||
                bounds.outHeight / options.inSampleSize > MAX_HEIGHT)
                options.inSampleSize *= 2
            bitmap = BitmapFactory.decodeFile(entrada.absolutePath, options)
                ?: throw IOException("unsupported image format")
            if (bitmap.width > MAX_WIDTH || bitmap.height > MAX_HEIGHT) {
                val scale = minOf(MAX_WIDTH.toFloat() / bitmap.width, MAX_HEIGHT.toFloat() / bitmap.height)
                val scaled = Bitmap.createScaledBitmap(
                    bitmap,
                    (bitmap.width * scale).toInt().coerceAtLeast(1),
                    (bitmap.height * scale).toInt().coerceAtLeast(1),
                    true
                )
                if (scaled !== bitmap) bitmap.recycle()
                bitmap = scaled
            }
            saida.outputStream().use { output ->
                if (!bitmap.compress(Bitmap.CompressFormat.JPEG, 90, output))
                    throw IOException("cannot encode image")
                output.fd.sync()
            }
            synchronized(this) {
                if (closed) {
                    saida.delete()
                    "C"
                } else {
                    Os.rename(saida.absolutePath, File(dir, "home-backdrop.jpg").absolutePath)
                    "R"
                }
            }
        } catch (_: Exception) {
            saida.delete()
            "F"
        } finally {
            bitmap?.recycle()
            entrada.delete()
        }
        synchronized(this) {
            if (!closed) event = resposta
        }
    }

    companion object {
        const val PEDIDO = 49119
        const val MAX_BYTES = 32 * 1024 * 1024
        const val MAX_DIMENSION = 32768
        const val MAX_WIDTH = 2560
        const val MAX_HEIGHT = 1440

        fun documento() = Intent(Intent.ACTION_OPEN_DOCUMENT).apply {
            addCategory(Intent.CATEGORY_OPENABLE)
            addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION)
            type = "image/*"
        }
    }
}
