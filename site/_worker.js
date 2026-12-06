export default {
  async fetch(request, env) {
    const url = new URL(request.url);
    if (url.hostname === 'dw3-definitive.pages.dev') {
      url.hostname = 'dw3.al4x.dev';
      return Response.redirect(url.toString(), 301);
    }
    return env.ASSETS.fetch(request);
  },
};
