#include <gst/gst.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    gst_init(&argc, &argv);

    // Argumentos passados no comando
    int porta = argc > 1 ? atoi(argv[1]) : 5000;

    // Montar o texto da pipeline (o %d é trocado pela porta)
    gchar *texto = g_strdup_printf(
        "udpsrc port=%d caps=\"video/mpegts,systemstream=true\" ! tsdemux name=d "
        "d. ! video/x-h264 ! queue ! h264parse ! avdec_h264 ! videoconvert ! autovideosink "
        "d. ! audio/mpeg ! queue ! fakesink",
        porta);

    // Criar a pipeline a partir do texto
    GError *erro = NULL;
    GstElement *pipeline = gst_parse_launch(texto, &erro);
    g_free(texto);
    if (erro != NULL)
    {
        g_printerr("Erro ao criar a pipeline: %s\n", erro->message);
        g_error_free(erro);
        return 1;
    }

    // Iniciar o pipeline
    gst_element_set_state(pipeline, GST_STATE_PLAYING);
    g_print("Recebendo na porta UDP %d e exibindo o video (Ctrl+C para sair)\n", porta);

    // Esperar indefinidamente até que o pipeline termine ou ocorra um erro
    GstBus *busao = gst_element_get_bus(pipeline);
    GstMessage *message = gst_bus_timed_pop_filtered(busao, GST_CLOCK_TIME_NONE, GST_MESSAGE_ERROR | GST_MESSAGE_EOS);

    // Variável para armazenar o código de retorno
    int codigo = 0;

    if (message && GST_MESSAGE_TYPE(message) == GST_MESSAGE_ERROR)
    {
        gst_message_parse_error(message, &erro, NULL);
        g_printerr("Erro no pipeline: %s\n", erro->message);
        g_error_free(erro);
        codigo = 1;
    }

    // Limpar e liberar memória
    if (message != NULL)
    {
        gst_message_unref(message);
    }
    gst_object_unref(busao);
    gst_element_set_state(pipeline, GST_STATE_NULL);
    gst_object_unref(pipeline);

    return codigo;
}
